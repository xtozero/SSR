#include "VulkanApi.h"

#include "IAgl.h"
#include "Memory/InlineMemoryAllocator.h"

#include "ShaderCompiler/ShaderCompiler.h"

#include "VulkanCommandList.h"
#include "VulkanDescriptorPool.h"
#include "VulkanFrameResourceCollection.h"
#include "VulkanResourceUploader.h"
#include "VulkanSwapchain.h"

#include <set>
#include <spirv_cross.hpp>
#include <vector>

#ifdef _WIN32
#include <vulkan/vulkan_win32.h>
#endif

using ::spirv_cross::ExecutionModel;
using ::spirv_cross::Resource;
using ::spirv_cross::SmallVector;
using ::spirv_cross::SPIRType;

namespace agl
{
    struct VulkanShaderReflectionLibrary
    {
        static ShaderType ResolveBindingStageFromExecutionModel( ExecutionModel executionModel )
        {
            switch ( executionModel )
            {
            case ExecutionModel::ExecutionModelVertex:
                return ShaderType::Vertex;
            case ExecutionModel::ExecutionModelGeometry:
                return ShaderType::Geometry;
            case ExecutionModel::ExecutionModelFragment:
                return ShaderType::Pixel;
            case ExecutionModel::ExecutionModelGLCompute:
                return ShaderType::Compute;
            case ExecutionModel::ExecutionModelRayGenerationKHR:
                [[fallthrough]];
            case ExecutionModel::ExecutionModelIntersectionKHR:
                [[fallthrough]];
            case ExecutionModel::ExecutionModelAnyHitKHR:
                [[fallthrough]];
            case ExecutionModel::ExecutionModelClosestHitKHR:
                [[fallthrough]];
            case ExecutionModel::ExecutionModelMissKHR:
                [[fallthrough]];
            case ExecutionModel::ExecutionModelCallableKHR:
                return ShaderType::Compute;
            case ExecutionModel::ExecutionModelTaskEXT:
                return ShaderType::Amplification;
            case ExecutionModel::ExecutionModelMeshEXT:
                return ShaderType::Mesh;
            default:
                break;
            }

            return ShaderType::None;
        }

        static void ExtractShaderParameters( const spirv_cross::Compiler& compiler, ShaderParameterMap& outParameterMap )
        {
            ShaderType bindingStage = ResolveBindingStageFromExecutionModel( compiler.get_execution_model() );

            auto AddParameter = [&]( const Resource& resource, ShaderParameterType parameterType, ShaderParameterAccess parameterAccess )
            {
                uint32 bindPoint = compiler.get_decoration( resource.id, spv::DecorationBinding );
                uint32 descriptorSet = compiler.get_decoration( resource.id, spv::DecorationDescriptorSet );

                SPIRType spirvType = compiler.get_type( resource.type_id );
                uint32 parameterSize = 0;

                if ( parameterType == ShaderParameterType::ConstantBuffer )
                {
                    parameterSize = static_cast<uint32>( compiler.get_declared_struct_size( spirvType ) );

                    for ( size_t i = 0; i < spirvType.member_types.size(); ++i )
                    {
                        auto memberIndex = static_cast<uint32>( i );

                        std::string_view paramName = compiler.get_member_name( resource.base_type_id, memberIndex );
                        bool isBindlessParam = paramName.starts_with( BindlessIndexTag );
                        if ( isBindlessParam )
                        {
                            paramName.remove_prefix( BindlessIndexTag.length() );
                        }

                        ShaderParameterType paramType = isBindlessParam ? ShaderParameterType::Bindless : ShaderParameterType::ConstantBufferValue;

                        uint32 offset = compiler.type_struct_member_offset( spirvType, memberIndex );
                        auto size = static_cast<uint32>( compiler.get_declared_struct_member_size( spirvType, memberIndex ) );

                        outParameterMap.AddParameter( paramName.data(), bindingStage, paramType, parameterAccess, bindPoint, descriptorSet, offset, size );
                    }
                }

                const std::string& name = compiler.get_name( resource.id );
                outParameterMap.AddParameter( name.c_str(), bindingStage, parameterType, parameterAccess, bindPoint, descriptorSet, 0, parameterSize );
            };

            spirv_cross::ShaderResources shaderResources = compiler.get_shader_resources();

            for ( const Resource& resource : shaderResources.uniform_buffers )
            {
                AddParameter( resource, ShaderParameterType::ConstantBuffer, ShaderParameterAccess::ReadOnly );
            }

            for ( const Resource& resource : shaderResources.storage_buffers )
            {
                auto parameterType = ShaderParameterType::Buffer;
                bool isReadOnly = false;

                const auto& baseType = compiler.get_type( resource.base_type_id );
                for ( uint32_t i = 0; i < baseType.member_types.size(); ++i )
                {
                    if ( compiler.has_member_decoration( resource.base_type_id, i, spv::DecorationNonWritable ) )
                    {
                        isReadOnly = true;
                        break;
                    }
                }

                auto parameterAccess = isReadOnly ? ShaderParameterAccess::ReadOnly : ShaderParameterAccess::ReadWrite;

                auto flags = compiler.get_buffer_block_flags(resource.id);

                AddParameter( resource, parameterType, parameterAccess );
            }

            for ( const Resource& resource : shaderResources.storage_images )
            {
                SPIRType spirvType = compiler.get_type( resource.type_id );
                bool isBuffer = spirvType.image.dim == spv::Dim::DimBuffer;
                auto parameterType = isBuffer ? ShaderParameterType::TexelBuffer : ShaderParameterType::Texture;

                AddParameter( resource, parameterType, ShaderParameterAccess::ReadWrite );
            }

            for ( const Resource& resource : shaderResources.separate_images )
            {
                SPIRType spirvType = compiler.get_type( resource.type_id );
                bool isBuffer = spirvType.image.dim == spv::Dim::DimBuffer;
                auto parameterType = isBuffer ? ShaderParameterType::TexelBuffer : ShaderParameterType::Texture;

                AddParameter( resource, parameterType, ShaderParameterAccess::ReadOnly );
            }

            for ( const Resource& resource : shaderResources.separate_samplers )
            {
                AddParameter( resource, ShaderParameterType::Sampler, ShaderParameterAccess::Unknown );
            }
        }
    };

    class Vulkan final : public IAgl
    {
    public:
        virtual AglType GetType() const override;

        virtual bool BootUp( const engine::PlatformWindowContext& windowCtx ) override;
        virtual void OnShutdown() override;

        virtual void HandleDeviceLost() override;
        virtual void AppSizeChanged() override;
        virtual void OnBeginFrameRendering() override;
        virtual void OnEndFrameRendering( uint32 oldFrameIndex, uint32 nextFrameIndex ) override;
        virtual void WaitGPU() override;
        virtual void WaitQueue( QueueType type ) override;

        virtual LockedResource Lock( Buffer* buffer, ResourceLockFlag lockFlag ) override;
        virtual void UnLock( Buffer* buffer ) override;

        virtual LockedResource Lock( Texture* texture, ResourceLockFlag lockFlag, uint32 subResource ) override;
        virtual void UnLock( Texture* texture, uint32 subResource ) override;

        virtual void GetRendererMultiSampleOption( MultiSampleOption* option ) override;
        virtual ICommandList* GetCommandList() override;
        virtual ICommandList* GetParallelCommandList() override;
        virtual IComputeCommandList* GetComputeCommandList() override;

        virtual BinaryChunk CompileShader( const BinaryChunk& source, std::vector<const char*>& defines, ShaderType type, const char* entryPoint ) const override;
        virtual bool BuildShaderMetaData( const BinaryChunk& byteCode, ShaderParameterMap& outParameterMap, ShaderParameterInfo& outParameterInfo ) const override;

        virtual std::filesystem::path GetShaderCacheFilePath() const override;

        virtual bool SupportsPSOCache() const override;
        virtual bool SupportsPSOLibraryCache() const override;
        virtual std::filesystem::path GetPSOCacheFilePath() const override;

        virtual bool SupportsHardwareRaytracing() const override;

        virtual bool SupportsMeshShader() const override;

        virtual bool SupportsWaveIntrinsics() const override;

        uint32 FindMemoryType( uint32 typeFilter, VkMemoryPropertyFlags properties ) const;

        VkInstance GetVulkanInstance() const;
        VkPhysicalDevice GetVulkanPhysicalDevice() const;
        VkDevice GetVulkanDevice() const;

        VkQueue GetVulkanGraphicsQueue() const;
        VkQueue GetVulkanPresentQueue() const;
        VkQueue GetVulkanComputeQueue() const;
        VkQueue GetVulkanTransferQueue() const;

        VulkanCommandListResourcePool& GetVulkanCmdPool( CommandListType type );
        VulkanDescriptorSetAllocator& GetVulkanFrameDescriptorSetAllocator();
        VkFence GetVulkanFrameFence() const;
        VulkanFrameResourceCollection& GetFrameResourceCollection();
        VulkanResourceUploader& GetUploader();

        virtual ~Vulkan() override;

    private:
        bool CreateDeviceDependentResource( const engine::PlatformWindowContext& windowCtx );
        bool CreateDeviceIndependentResource();

        VkPhysicalDevice SelectPhysicalDevice( const std::vector<VkPhysicalDevice>& physicalDevices );

        VkInstance m_vkInstance = VK_NULL_HANDLE;
        VkPhysicalDevice m_vkPhysicalDevice = VK_NULL_HANDLE;
        VkDevice m_vkDevice = VK_NULL_HANDLE;

        VkPhysicalDeviceMemoryProperties m_memoryProperties;

        VkQueue m_vkGraphicsQueue = VK_NULL_HANDLE;
        VkQueue m_vkPresentQueue = VK_NULL_HANDLE;
        VkQueue m_vkComputeQueue = VK_NULL_HANDLE;
        VkQueue m_vkTransferQueue = VK_NULL_HANDLE;

        std::vector<VkFence, InlineAllocator<VkFence, 2>> m_frameFences;

        ShaderCompiler m_shaderCompiler;

        uint32 m_frameIndex = 0;

        std::vector<VulkanCommandList, InlineAllocator<VulkanCommandList, 2>> m_commandList;
        std::vector<VulkanComputeCommandList, InlineAllocator<VulkanComputeCommandList, 2>> m_computeCommandList;

        VulkanCommandListResourcePool m_cmdListResourcePools[3];

        std::vector<VulkanFrameResourceCollection, InlineAllocator<VulkanFrameResourceCollection, 2>> m_frameResources;

        VulkanResourceUploader m_uploader;

        std::vector<VulkanDescriptorSetAllocator, InlineAllocator<VulkanDescriptorSetAllocator, 2>> m_frameDescriptorSetAllocator;
    };

    AglType Vulkan::GetType() const
    {
        return AglType::Vulkan;
    }

    bool Vulkan::BootUp( const engine::PlatformWindowContext& windowCtx )
    {
        if ( CreateDeviceIndependentResource() == false )
        {
            return false;
        }

        if ( CreateDeviceDependentResource( windowCtx ) == false )
        {
            return false;
        }

        if ( m_shaderCompiler.Initialize( D3D_SHADER_MODEL_6_8 ) == false )
        {
            return false;
        }

        return true;
    }

    void Vulkan::OnShutdown()
    {
        for ( VulkanCommandList& commandList : m_commandList )
        {
            commandList.Prepare();
        }
        m_commandList.clear();

        for ( VkFence frameFence : m_frameFences )
        {
            if ( frameFence != VK_NULL_HANDLE )
            {
                vkDestroyFence( GetVulkanDevice(), frameFence, nullptr );
            }
        }
        m_frameFences.clear();

        for ( auto& cmdListResourcePool : m_cmdListResourcePools )
        {
            cmdListResourcePool.Destroy();
        }

        for ( auto& frameResourceCollection : m_frameResources )
        {
            frameResourceCollection.ReleaseResources();
        }

        for ( auto& descriptorSetAllocator : m_frameDescriptorSetAllocator )
        {
            descriptorSetAllocator.Destroy();
        }
    }

    void Vulkan::HandleDeviceLost()
    {
    }

    void Vulkan::AppSizeChanged()
    {
    }

    void Vulkan::OnBeginFrameRendering()
    {
        for ( auto& cmdPool : m_cmdListResourcePools )
        {
            cmdPool.Prepare();
        }

        GetCommandList()->Prepare();
        GetComputeCommandList()->Prepare();

        m_uploader.Prepare();

        VkFence frameFence = GetVulkanFrameFence();
        VkResult result = vkResetFences( GetVulkanDevice(), 1, &frameFence );
        assert( result == VK_SUCCESS );
    }

    void Vulkan::OnEndFrameRendering( [[maybe_unused]] uint32 oldFrameIndex, uint32 nextFrameIndex )
    {
        if ( m_frameIndex == nextFrameIndex )
        {
            return;
        }

        VkFence frameFence = GetVulkanFrameFence();
        VkResult result = vkQueueSubmit2( VulkanGraphicsQueue(), 0, nullptr, frameFence );
        assert( result == VK_SUCCESS );

        m_frameIndex = nextFrameIndex;
        frameFence = GetVulkanFrameFence();

        constexpr uint64 MaxWaitTime = std::numeric_limits<uint64>::max();
        result = vkWaitForFences( GetVulkanDevice(), 1, &frameFence, VK_TRUE, MaxWaitTime );
        assert( result == VK_SUCCESS );

        VulkanFrameResources().ReleaseResources();
        VulkanFrameDescriptorSetAllocator().Reset();
    }

    void Vulkan::WaitGPU()
    {
        vkDeviceWaitIdle( m_vkDevice );
    }

    void Vulkan::WaitQueue( QueueType type )
    {
    }

    LockedResource Vulkan::Lock( Buffer* buffer, ResourceLockFlag lockFlag )
    {
        auto vulkanBuffer = static_cast<VulkanBuffer*>( buffer );
        if ( vulkanBuffer == nullptr )
        {
            return {};
        }

        return vulkanBuffer->Lock( lockFlag );
    }

    void Vulkan::UnLock( Buffer* buffer )
    {
        auto vulkanBuffer = static_cast<VulkanBuffer*>( buffer );
        if ( vulkanBuffer == nullptr )
        {
            return;
        }

        return vulkanBuffer->UnLock();
    }

    LockedResource Vulkan::Lock( Texture* texture, ResourceLockFlag lockFlag, uint32 subResource )
    {
        auto vulkanTexture = static_cast<VulkanTexture*>( texture );
        if ( vulkanTexture == nullptr )
        {
            return {};
        }

        return vulkanTexture->Lock( subResource );
    }

    void Vulkan::UnLock( Texture* texture, uint32 subResource )
    {
        auto vulkanTexture = static_cast<VulkanTexture*>( texture );
        if ( vulkanTexture == nullptr )
        {
            return;
        }

        vulkanTexture->UnLock( subResource );
    }

    void Vulkan::GetRendererMultiSampleOption( MultiSampleOption* option )
    {
    }

    ICommandList* Vulkan::GetCommandList()
    {
        return &m_commandList[m_frameIndex];
    }

    ICommandList* Vulkan::GetParallelCommandList()
    {
        return nullptr;
    }

    IComputeCommandList* Vulkan::GetComputeCommandList()
    {
        return &m_computeCommandList[m_frameIndex];
    }

    BinaryChunk Vulkan::CompileShader( const BinaryChunk& source, std::vector<const char*>& defines, ShaderType type, const char* entryPoint ) const
    {
        return m_shaderCompiler.CompileToDXIL( source, defines, type, entryPoint ).GetByteCode();
    }

    bool Vulkan::BuildShaderMetaData( const BinaryChunk& byteCode, ShaderParameterMap& outParameterMap, ShaderParameterInfo& outParameterInfo ) const
    {
        if ( byteCode.Size() % 4 != 0 )
        {
            assert( false && "Invalid SPIR-V size" );
            return false;
        }

        auto ir = reinterpret_cast<const uint32*>( byteCode.Data() );
        uint32 wordCount = byteCode.Size() / sizeof( uint32 );
        spirv_cross::Compiler compiler( ir, wordCount );

        VulkanShaderReflectionLibrary::ExtractShaderParameters( compiler, outParameterMap );

        BuildShaderParameterInfo( outParameterMap.GetParameterMap(), outParameterInfo );

        return true;
    }

    std::filesystem::path Vulkan::GetShaderCacheFilePath() const
    {
        return {};
    }

    bool Vulkan::SupportsPSOCache() const
    {
        return false;
    }

    bool Vulkan::SupportsPSOLibraryCache() const
    {
        return false;
    }

    std::filesystem::path Vulkan::GetPSOCacheFilePath() const
    {
        return {};
    }

    bool Vulkan::SupportsHardwareRaytracing() const
    {
        return false;
    }

    bool Vulkan::SupportsMeshShader() const
    {
        return false;
    }

    bool Vulkan::SupportsWaveIntrinsics() const
    {
        return false;
    }

    uint32 Vulkan::FindMemoryType( uint32 typeFilter, VkMemoryPropertyFlags properties ) const
    {
        for ( uint32 i = 0; i < m_memoryProperties.memoryTypeCount; ++i )
        {
            if ( ( typeFilter & ( 1 << i ) ) && ( ( m_memoryProperties.memoryTypes[i].propertyFlags & properties ) == properties ) )
            {
                return i;
            }
        }

        assert( false );
        return 0;
    }

    VkInstance Vulkan::GetVulkanInstance() const
    {
        return m_vkInstance;
    }

    VkPhysicalDevice Vulkan::GetVulkanPhysicalDevice() const
    {
        return m_vkPhysicalDevice;
    }

    VkDevice Vulkan::GetVulkanDevice() const
    {
        return m_vkDevice;
    }

    VkQueue Vulkan::GetVulkanGraphicsQueue() const
    {
        return m_vkGraphicsQueue;
    }

    VkQueue Vulkan::GetVulkanPresentQueue() const
    {
        return m_vkPresentQueue;
    }

    VkQueue Vulkan::GetVulkanComputeQueue() const
    {
        return m_vkComputeQueue;
    }

    VkQueue Vulkan::GetVulkanTransferQueue() const
    {
        return m_vkTransferQueue;
    }

    VulkanCommandListResourcePool& Vulkan::GetVulkanCmdPool( CommandListType type )
    {
        switch ( type )
        {
        case CommandListType::General:
        case CommandListType::Compute:
        case CommandListType::Copy:
            return m_cmdListResourcePools[type];
        default:
            break;
        }

        assert( false );
        return m_cmdListResourcePools[0];
    }

    VulkanDescriptorSetAllocator& Vulkan::GetVulkanFrameDescriptorSetAllocator()
    {
        return m_frameDescriptorSetAllocator[m_frameIndex];
    }

    VkFence Vulkan::GetVulkanFrameFence() const
    {
        return m_frameFences[m_frameIndex];
    }

    VulkanFrameResourceCollection& Vulkan::GetFrameResourceCollection()
    {
        return m_frameResources[m_frameIndex];
    }

    VulkanResourceUploader& Vulkan::GetUploader()
    {
        return m_uploader;
    }

    Vulkan::~Vulkan()
    {
        if ( m_vkDevice != VK_NULL_HANDLE )
        {
            vkDestroyDevice( m_vkDevice, nullptr );
        }

        if ( m_vkInstance != VK_NULL_HANDLE )
        {
            vkDestroyInstance( m_vkInstance, nullptr );
        }
    }

    bool Vulkan::CreateDeviceDependentResource( const engine::PlatformWindowContext& windowCtx )
    {
        uint32 physicalDeviceCount = 0;
        vkEnumeratePhysicalDevices( m_vkInstance, &physicalDeviceCount, nullptr );
        if ( physicalDeviceCount == 0 )
        {
            return false;
        }

        std::vector<VkPhysicalDevice> physicalDevices( physicalDeviceCount );
        VkResult result = vkEnumeratePhysicalDevices( m_vkInstance, &physicalDeviceCount, physicalDevices.data() );
        if ( result != VK_SUCCESS )
        {
            return false;
        }

        m_vkPhysicalDevice = SelectPhysicalDevice( physicalDevices );

        VkSurfaceKHR surface = VulkanSwapchain::CreateSurface( m_vkInstance, windowCtx );
        if ( surface == VK_NULL_HANDLE )
        {
            return false;
        }

        uint32 queueFamilyCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties( m_vkPhysicalDevice, &queueFamilyCount, nullptr );
        std::vector<VkQueueFamilyProperties> queueFamilyProperties( queueFamilyCount );
        vkGetPhysicalDeviceQueueFamilyProperties( m_vkPhysicalDevice, &queueFamilyCount, queueFamilyProperties.data() );

        int32 computeFamilyIndex = -1;
        int32 transferFamilyIndex = -1;
        int32 graphicsFamilyIndex = -1;
        int32 presentFamilyIndex = -1;
        for ( uint32 i = 0; i < queueFamilyCount; ++i )
        {
            if ( ( queueFamilyProperties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT )
                && ( queueFamilyProperties[i].queueFlags & VK_QUEUE_COMPUTE_BIT )
                && ( queueFamilyProperties[i].queueFlags & VK_QUEUE_TRANSFER_BIT ) )
            {
                graphicsFamilyIndex = i;

                VkBool32 presentSupported = false;
                vkGetPhysicalDeviceSurfaceSupportKHR( m_vkPhysicalDevice, i, surface, &presentSupported );
                if ( presentSupported )
                {
                    presentFamilyIndex = i;
                }
            }
            else if ( queueFamilyProperties[i].queueFlags & VK_QUEUE_COMPUTE_BIT )
            {
                computeFamilyIndex = i;
            }
            else if ( queueFamilyProperties[i].queueFlags & VK_QUEUE_TRANSFER_BIT )
            {
                transferFamilyIndex = i;
            }

            if ( ( computeFamilyIndex != -1 )
                && ( transferFamilyIndex != -1 )
                && ( graphicsFamilyIndex != -1 )
                && ( presentFamilyIndex != -1 ) )
            {
                break;
            }
        }

        vkDestroySurfaceKHR( m_vkInstance, surface, nullptr );

        if ( ( computeFamilyIndex == -1 )
            || ( transferFamilyIndex == -1 )
            || ( graphicsFamilyIndex == -1 )
            || ( presentFamilyIndex == -1 ) )
        {
            return false;
        }

        if ( graphicsFamilyIndex != presentFamilyIndex )
        {
            return false;
        }

        std::set<int32> uniqueQueueFamilies;
        uniqueQueueFamilies.emplace( computeFamilyIndex );
        uniqueQueueFamilies.emplace( transferFamilyIndex );
        uniqueQueueFamilies.emplace( graphicsFamilyIndex );
        uniqueQueueFamilies.emplace( presentFamilyIndex );

        std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
        queueCreateInfos.reserve( 4 );

        constexpr float queuePriorities = 1.f;
        for ( int32 queueFamily : uniqueQueueFamilies )
        {
            if ( queueFamily < 0 )
            {
                continue;
            }

            VkDeviceQueueCreateInfo queueCreateInfo = {
                .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                .queueFamilyIndex = static_cast<uint32>( queueFamily ),
                .queueCount = 1,
                .pQueuePriorities = &queuePriorities,
            };

            queueCreateInfos.emplace_back( queueCreateInfo );
        }

        VkPhysicalDeviceVulkan13Features vulkan13Features = {
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
            .synchronization2 = VK_TRUE,
            .dynamicRendering = VK_TRUE,
        };

        VkPhysicalDeviceFeatures2 deviceFeatures = {
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
            .pNext = &vulkan13Features,
            .features = {
                .geometryShader = VK_TRUE,
                .samplerAnisotropy = VK_TRUE,
                .fragmentStoresAndAtomics = VK_TRUE,
                .shaderStorageImageReadWithoutFormat = VK_TRUE,
                .shaderStorageImageWriteWithoutFormat = VK_TRUE,
            }
        };

        std::vector<const char*> deviceExtensions = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

        VkDeviceCreateInfo createInfo = {
            .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
            .pNext = &deviceFeatures,
            .queueCreateInfoCount = static_cast<uint32>( queueCreateInfos.size() ),
            .pQueueCreateInfos = queueCreateInfos.data(),
            .enabledExtensionCount = static_cast<uint32>( deviceExtensions.size() ),
            .ppEnabledExtensionNames = deviceExtensions.data(),
        };

        result = vkCreateDevice( m_vkPhysicalDevice, &createInfo, nullptr, &m_vkDevice );
        if ( result != VK_SUCCESS )
        {
            return false;
        }

        vkGetDeviceQueue( m_vkDevice, graphicsFamilyIndex, 0, &m_vkGraphicsQueue );
        vkGetDeviceQueue( m_vkDevice, presentFamilyIndex, 0, &m_vkPresentQueue );
        vkGetDeviceQueue( m_vkDevice, computeFamilyIndex, 0, &m_vkComputeQueue );
        vkGetDeviceQueue( m_vkDevice, transferFamilyIndex, 0, &m_vkTransferQueue );

        m_frameFences.resize( DefaultAgl::GetBufferCount() );
        for ( auto& frameFence : m_frameFences )
        {
            VkFenceCreateInfo fenceCreateInfo = {
                .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
                .flags = VK_FENCE_CREATE_SIGNALED_BIT,
            };

            result = vkCreateFence( VulkanDevice(), &fenceCreateInfo, nullptr, &frameFence );
            if ( result != VK_SUCCESS )
            {
                return false;
            }
        }

        m_cmdListResourcePools[CommandListType::General].Initialize( graphicsFamilyIndex );
        m_cmdListResourcePools[CommandListType::Compute].Initialize( computeFamilyIndex );
        m_cmdListResourcePools[CommandListType::Copy].Initialize( transferFamilyIndex );

        m_commandList.resize( DefaultAgl::GetBufferCount() );
        for ( VulkanCommandList& commandList : m_commandList )
        {
            commandList.Initialize();
        }

        m_computeCommandList.resize( DefaultAgl::GetBufferCount() );
        for ( VulkanComputeCommandList& commandList : m_computeCommandList )
        {
            commandList.Initialize();
        }

        vkGetPhysicalDeviceMemoryProperties( m_vkPhysicalDevice, &m_memoryProperties );

        return true;
    }

    bool Vulkan::CreateDeviceIndependentResource()
    {
        std::vector<const char*> instanceExtensions = { VK_KHR_SURFACE_EXTENSION_NAME };

#ifdef _WIN32
        instanceExtensions.emplace_back( VK_KHR_WIN32_SURFACE_EXTENSION_NAME );
#endif

#ifdef _DEBUG
        instanceExtensions.emplace_back( VK_EXT_DEBUG_UTILS_EXTENSION_NAME );
#endif

        VkApplicationInfo appInfo = {
            .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
            .pApplicationName = "Vulkan",
            .applicationVersion = VK_MAKE_VERSION( 1, 0, 0 ),
            .pEngineName = "Vulkan",
            .engineVersion = VK_MAKE_VERSION( 1, 0, 0 ),
            .apiVersion = VK_API_VERSION_1_4,
        };

        VkInstanceCreateInfo createInfo = {
            .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
            .pApplicationInfo = &appInfo,
            .enabledExtensionCount = static_cast<uint32>( instanceExtensions.size() ),
            .ppEnabledExtensionNames = instanceExtensions.data(),
        };

#ifdef _DEBUG
        const char* validationLayerName = "VK_LAYER_KHRONOS_validation";
        {
            uint32 instanceLayerCount = 0;
            vkEnumerateInstanceLayerProperties( &instanceLayerCount, nullptr );

            std::vector<VkLayerProperties> instanceLayerProperties( instanceLayerCount );
            vkEnumerateInstanceLayerProperties( &instanceLayerCount, instanceLayerProperties.data() );
            for ( const VkLayerProperties& layerProperties : instanceLayerProperties )
            {
                if ( std::strcmp( layerProperties.layerName, validationLayerName ) == 0 )
                {
                    createInfo.enabledLayerCount = 1;
                    createInfo.ppEnabledLayerNames = &validationLayerName;
                    break;
                }
            }
        }
#endif

        VkResult result = vkCreateInstance( &createInfo, nullptr, &m_vkInstance );
        if ( result != VK_SUCCESS )
        {
            return false;
        }

        m_frameResources.resize( DefaultAgl::GetBufferCount() );
        m_frameDescriptorSetAllocator.resize( DefaultAgl::GetBufferCount() );

        vkSetDebugUtilsObjectNameEXT = reinterpret_cast<PFN_vkSetDebugUtilsObjectNameEXT>(
            vkGetInstanceProcAddr(
                m_vkInstance,
                "vkSetDebugUtilsObjectNameEXT"
            )
        );

        return true;
    }

    VkPhysicalDevice Vulkan::SelectPhysicalDevice( const std::vector<VkPhysicalDevice>& physicalDevices )
    {
        for ( VkPhysicalDevice physicalDevice : physicalDevices )
        {
            VkPhysicalDeviceProperties properties;
            vkGetPhysicalDeviceProperties( physicalDevice, &properties);

            if ( properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU )
            {
                return physicalDevice;
            }
        }

        return VK_NULL_HANDLE;
    }

    Owner<IAgl*> CreateVulkanGraphicsApi()
    {
        return new Vulkan();
    }

    static Vulkan& GetVulkan()
    {
        auto vulkanApi = static_cast<Vulkan*>( GetInterface<IAgl>() );
        return *vulkanApi;
    }

    uint32 FindVulkanMemoryType( uint32 typeFilter, VkMemoryPropertyFlags properties )
    {
        return GetVulkan().FindMemoryType( typeFilter, properties );
    }

    VkInstance VulkanInstance()
    {
        return GetVulkan().GetVulkanInstance();
    }

    VkPhysicalDevice VulkanPhysicalDevice()
    {
        return GetVulkan().GetVulkanPhysicalDevice();
    }

    VkDevice VulkanDevice()
    {
        return GetVulkan().GetVulkanDevice();
    }

    VkQueue VulkanGraphicsQueue()
    {
        return GetVulkan().GetVulkanGraphicsQueue();
    }

    VkQueue VulkanPresentQueue()
    {
        return GetVulkan().GetVulkanPresentQueue();
    }

    VkQueue VulkanComputeQueue()
    {
        return GetVulkan().GetVulkanComputeQueue();
    }

    VkQueue VulkanTransferQueue()
    {
        return GetVulkan().GetVulkanTransferQueue();
    }

    VulkanCommandListResourcePool& VulkanCmdPool( CommandListType type )
    {
        return GetVulkan().GetVulkanCmdPool( type );
    }

    VulkanDescriptorSetAllocator& VulkanFrameDescriptorSetAllocator()
    {
        return GetVulkan().GetVulkanFrameDescriptorSetAllocator();
    }

    VulkanFrameResourceCollection& VulkanFrameResources()
    {
        return GetVulkan().GetFrameResourceCollection();
    }

    VulkanResourceUploader& VulkanUploader()
    {
        return GetVulkan().GetUploader();
    }

    PFN_vkSetDebugUtilsObjectNameEXT vkSetDebugUtilsObjectNameEXT;

    void SetVulkanObjectDebugName( void* object, VkObjectType objectType, const char* name )
    {
#ifdef _DEBUG
        if ( object == nullptr )
        {
            return;
        }

        VkDebugUtilsObjectNameInfoEXT nameInfo = {
            .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT,
            .objectType = objectType,
            .objectHandle = reinterpret_cast<uint64>( object ),
            .pObjectName = name,
        };
        vkSetDebugUtilsObjectNameEXT( VulkanDevice(), &nameInfo );
#endif
    }
}
