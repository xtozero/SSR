#include "VulkanResourceManager.h"

#include "VulkanBlendState.h"
#include "VulkanBuffer.h"
#include "VulkanDepthStencilState.h"
#include "VulkanFlagConverter.h"
#include "VulkanPipelineState.h"
#include "VulkanQuery.h"
#include "VulkanRasterizerState.h"
#include "VulkanSamplerState.h"
#include "VulkanShaders.h"
#include "VulkanSwapchain.h"
#include "VulkanTexture.h"
#include "VulkanVertexLayout.h"
#include "VulkanViewport.h"

namespace agl
{
    void VulkanResourceManager::Shutdown()
    {
        for ( auto pipeline : m_graphicsPipeline | std::views::values )
        {
            vkDestroyPipeline( VulkanDevice(), pipeline, nullptr );
        }

        for ( auto pipeline : m_computePipeline | std::views::values )
        {
            vkDestroyPipeline( VulkanDevice(), pipeline, nullptr );
        }
    }

    Texture* VulkanResourceManager::CreateTexture( const TextureDesc& desc, const char* debugName, ResourceState initialState, const ResourceInitData* initData ) const
    {
        Texture* newTexture = nullptr;

        if ( IsTexture2D( desc ) )
        {
            newTexture = new VulkanTexture2D( desc, debugName, initialState, initData );
        }
        else if ( IsTexture3D( desc ) )
        {
            newTexture = new VulkanTexture3D( desc, debugName, initialState, initData );
        }

        return newTexture;
    }

    Buffer* VulkanResourceManager::CreateBuffer( const BufferDesc& desc, const char* debugName, ResourceState initialState, const void* initData ) const
    {
        // TODO
        return new VulkanBuffer( desc, debugName, initialState, initData );
    }

    VertexLayout* VulkanResourceManager::CreateVertexLayout( const VertexShader* vs, const VertexLayoutData* layoutData, uint32 size ) const
    {
        return new VulkanVertexLayout( std::span{ layoutData, size } );
    }

    ComputeShader* VulkanResourceManager::CreateComputeShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanComputeShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    VertexShader* VulkanResourceManager::CreateVertexShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanVertexShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    GeometryShader* VulkanResourceManager::CreateGeometryShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanGeometryShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    PixelShader* VulkanResourceManager::CreatePixelShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanPixelShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    MeshShader* VulkanResourceManager::CreateMeshShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanMeshShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    AmplificationShader* VulkanResourceManager::CreateAmplificationShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanAmplificationShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    RayGenerationShader* VulkanResourceManager::CreateRayGenerationShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanRayGenerationShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    IntersectionShader* VulkanResourceManager::CreateIntersectionShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanIntersectionShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    AnyHitShader* VulkanResourceManager::CreateAnyHitShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanAnyHitShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    ClosestHitShader* VulkanResourceManager::CreateClosestHitShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanClosestHitShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    MissShader* VulkanResourceManager::CreateMissShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanMissShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    CallableShader* VulkanResourceManager::CreateCallableShader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo ) const
    {
        return new VulkanCallableShader( byteCode, byteCodeSize, entryPoint, paramInfo );
    }

    BlendState* VulkanResourceManager::CreateBlendState( const BlendStateDesc& desc ) const
    {
        return new VulkanBlendState( desc );
    }

    DepthStencilState* VulkanResourceManager::CreateDepthStencilState( const DepthStencilStateDesc& desc ) const
    {
        return new VulkanDepthStencilState( desc );
    }

    RasterizerState* VulkanResourceManager::CreateRasterizerState( const RasterizerStateDesc& desc ) const
    {
        return new VulkanRasterizerState( desc );
    }

    SamplerState* VulkanResourceManager::CreateSamplerState( const SamplerStateDesc& desc ) const
    {
        return new VulkanSamplerState( desc );
    }

    GraphicsPipelineState* VulkanResourceManager::CreatePipelineState( const GraphicsPipelineStateDesc& desc )
    {
        auto cached = m_graphicsPipelineState.find( desc );
        if ( cached != std::end( m_graphicsPipelineState ) )
        {
            return cached->second.Get();
        }

        auto pipelineState = new VulkanGraphicsPipelineState( desc );
        m_graphicsPipelineState.emplace( desc, pipelineState );

        EnqueueRenderTask(
            [state = pipelineState]()
            {
                state->Init();
            } );

        return pipelineState;
    }

    ComputePipelineState* VulkanResourceManager::CreatePipelineState( const ComputePipelineStateDesc& desc )
    {
        auto cached = m_computePipelineState.find( desc );
        if ( cached != std::end( m_computePipelineState ) )
        {
            return cached->second.Get();
        }

        auto pipelineState = new VulkanComputePipelineState( desc );
        m_computePipelineState.emplace( desc, pipelineState );

        EnqueueRenderTask(
            [state = pipelineState]()
            {
                state->Init();
            } );

        return pipelineState;
    }

    Canvas* VulkanResourceManager::CreateCanvas( uint32 width, uint32 height, const engine::PlatformWindowContext& windowCtx, ResourceFormat format, const float4& clearColor ) const
    {
        return new VulkanSwapchain( width, height, DefaultAgl::GetBufferCount(), windowCtx, VulkanFlagConverter::ConvertToFormat( format ), clearColor );
    }

    Viewport* VulkanResourceManager::CreateViewport( uint32 width, uint32 height, ResourceFormat format, const float4& bgColor ) const
    {
        return new VulkanViewport( width, height, VulkanFlagConverter::ConvertToFormat( format ), bgColor );
    }

    Viewport* VulkanResourceManager::CreateViewport( Canvas& canvas ) const
    {
        return new VulkanViewport( *reinterpret_cast<VulkanSwapchain*>( &canvas ) );
    }

    GpuTimer* VulkanResourceManager::CreateGpuTimer() const
    {
        // TODO
        return new VulkanGpuTimer();
    }

    OcclusionQuery* VulkanResourceManager::CreateOcclusionQuery() const
    {
        // TODO
        return new VulkanOcclusionTest();
    }

    PipelineStatistics* VulkanResourceManager::CreatePipelineStatistics() const
    {
        // TODO
        return new VulkanPipelineStatistics();
    }

    void VulkanResourceManager::SetPSOCache( std::map<uint64, BinaryChunk>& psoCache )
    {
    }

    void VulkanResourceManager::SetPSOCache( const BinaryChunk& psoCache )
    {
    }

    BinaryChunk VulkanResourceManager::SerializePSOLibraryCache()
    {
        return {};
    }

    void VulkanResourceManager::PostReloadShaders()
    {
    }

    BLAS* VulkanResourceManager::CreateBLAS( const BLASDesc& desc, const char* debugName ) const
    {
        return nullptr;
    }

    TLAS* VulkanResourceManager::CreateTLAS( const TLASDesc& desc, const char* debugName ) const
    {
        return nullptr;
    }

    RaytracingPipelineState* VulkanResourceManager::CreateRaytracingPipelineState( const RaytracingPipelineStateDesc& desc )
    {
        return nullptr;
    }

    VkPipeline VulkanResourceManager::FindOrCreate( const VulkanComputePipelineState* pipelineState )
    {
        size_t psoHash = pipelineState->GetHash();
        auto found = m_computePipeline.find( psoHash );
        if ( found != std::end( m_computePipeline ) )
        {
            return found->second;
        }

        VkComputePipelineCreateInfo createInfo = {
            .sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
            .stage = pipelineState->GetComputeShader().GetShaderStageCreateInfo(),
            .layout = pipelineState->GetPipelineLayout().GetLayout(),
            .basePipelineHandle = VK_NULL_HANDLE,
            .basePipelineIndex = -1,
        };

        VkPipeline newPipeline = VK_NULL_HANDLE;
        VkResult result = vkCreateComputePipelines( VulkanDevice(), VK_NULL_HANDLE, 1, &createInfo, nullptr, &newPipeline );
        assert( result == VK_SUCCESS );

        m_computePipeline.emplace( psoHash, newPipeline );

        return newPipeline;
    }

    VkPipeline VulkanResourceManager::FindOrCreate( const VulkanGraphicsPipelineState* pipelineState, const std::span<VkFormat>& rtvFormats, VkFormat dsvFormat )
    {
        struct GraphicsPipelineStateHasher
        {
            size_t operator()( const GraphicsPipelineState* state, const std::span<VkFormat>& rtvFormats, VkFormat dsvFormat ) const
            {
                size_t hash = state ? state->GetHash() : 0;

                const auto numRTVFormats = static_cast<int32>( rtvFormats.size() );
                for ( int32 i = 0; i < numRTVFormats; ++i )
                {
                    int32 salt = ( ( i + 1 ) * 19937 );
                    HashCombine( hash, static_cast<int32>( rtvFormats[i] ) + salt );
                }

                const int32 salt = ( ( numRTVFormats + 1 ) * 19937 );
                HashCombine( hash, static_cast<int32>( dsvFormat ) + salt );

                return hash;
            }
        } hasher;

        size_t psoHash = hasher( pipelineState, rtvFormats, dsvFormat );

        auto found = m_graphicsPipeline.find( psoHash );
        if ( found != std::end( m_graphicsPipeline ) )
        {
            return found->second;
        }

        static VkPipelineVertexInputStateCreateInfo defaultVertexInputStateCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
            .vertexBindingDescriptionCount = 0,
            .pVertexBindingDescriptions = nullptr,
            .vertexAttributeDescriptionCount = 0,
            .pVertexAttributeDescriptions = nullptr,
        };

        static VkPipelineViewportStateCreateInfo defaultViewportStateCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
            .viewportCount = 0,
            .pViewports = nullptr,
            .scissorCount = 0,
            .pScissors = nullptr,
        };

        static VkPipelineRasterizationStateCreateInfo defaultRasterStateCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
            .depthClampEnable = VK_FALSE,
            .rasterizerDiscardEnable = VK_FALSE,
            .polygonMode = VK_POLYGON_MODE_FILL,
            .cullMode = VK_CULL_MODE_BACK_BIT,
            .frontFace = VK_FRONT_FACE_CLOCKWISE,
            .depthBiasEnable = VK_FALSE,
            .depthBiasConstantFactor = 0.f,
            .depthBiasClamp = 0.f,
            .depthBiasSlopeFactor = 0.f,
            .lineWidth = 1.f,
        };

        static VkPipelineMultisampleStateCreateInfo defaultMultisampleStateCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
            .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
            .sampleShadingEnable = VK_FALSE,
            .minSampleShading = 1.f,
            .pSampleMask = nullptr,
            .alphaToCoverageEnable = VK_FALSE,
            .alphaToOneEnable = VK_FALSE,
        };

        constexpr VkColorComponentFlags allWriteMask = VK_COLOR_COMPONENT_R_BIT
                | VK_COLOR_COMPONENT_G_BIT
                | VK_COLOR_COMPONENT_B_BIT
                | VK_COLOR_COMPONENT_A_BIT;
        static VkPipelineColorBlendAttachmentState defaultColorBlendAttachmentState[MaxRendertagets] = {
            { .blendEnable = VK_FALSE, .colorWriteMask = allWriteMask },
            { .blendEnable = VK_FALSE, .colorWriteMask = allWriteMask },
            { .blendEnable = VK_FALSE, .colorWriteMask = allWriteMask },
            { .blendEnable = VK_FALSE, .colorWriteMask = allWriteMask },
            { .blendEnable = VK_FALSE, .colorWriteMask = allWriteMask },
            { .blendEnable = VK_FALSE, .colorWriteMask = allWriteMask },
            { .blendEnable = VK_FALSE, .colorWriteMask = allWriteMask },
            { .blendEnable = VK_FALSE, .colorWriteMask = allWriteMask },
        };

        static VkDynamicState dynamicStates[] = { VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT, VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT };
        static VkPipelineDynamicStateCreateInfo defaultDynamicStateCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
            .dynamicStateCount = std::extent_v<decltype(dynamicStates)>,
            .pDynamicStates = dynamicStates,
        };

        VkPipelineRenderingCreateInfo renderingCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
            .colorAttachmentCount = static_cast<uint32>( rtvFormats.size() ),
            .pColorAttachmentFormats = rtvFormats.data(),
            .depthAttachmentFormat = dsvFormat,
            .stencilAttachmentFormat = dsvFormat,
        };

        const VulkanGraphicsPipelineStateDesc& desc = pipelineState->GetDesc();

        std::vector<VkPipelineShaderStageCreateInfo, InlineAllocator<VkPipelineShaderStageCreateInfo, NumNonRTShaderTypes<int32>>> stages;
        auto AddShaderStage = [&stages]( const auto& stage )
        {
            if ( stage.Get() != nullptr )
            {
                stages.emplace_back( stage->GetShaderStageCreateInfo() );
            }
        };

        AddShaderStage( desc.m_vertexShader );
        AddShaderStage( desc.m_geometryShader );
        AddShaderStage( desc.m_pixelShader );
        AddShaderStage( desc.m_meshShader );
        AddShaderStage( desc.m_amplificationShader );

        VkPipelineInputAssemblyStateCreateInfo inputAssemblyStateCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
            .topology = VulkanFlagConverter::ConvertToPrimitiveTopology( desc.m_primitiveType ),
            .primitiveRestartEnable = VK_FALSE,
        };

        VkPipelineColorBlendStateCreateInfo blendStateCreateInfo = desc.m_blendState.Get()
                ? desc.m_blendState->GetCreateInfo()
                : VkPipelineColorBlendStateCreateInfo{
                    .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
                    .logicOpEnable = VK_FALSE,
                    .logicOp = VK_LOGIC_OP_NO_OP,
                    .pAttachments = defaultColorBlendAttachmentState,
                    .blendConstants = { 0.f, 0.f, 0.f, 0.f }
                };

        blendStateCreateInfo.attachmentCount = static_cast<uint32>( rtvFormats.size() );

        VkGraphicsPipelineCreateInfo pipelineCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
            .pNext = &renderingCreateInfo,
            .stageCount = static_cast<uint32>( stages.size() ),
            .pStages = stages.data(),
            .pVertexInputState = desc.m_vertexLayout.Get() ? &desc.m_vertexLayout->GetCreateInfo() : &defaultVertexInputStateCreateInfo,
            .pInputAssemblyState = &inputAssemblyStateCreateInfo,
            .pTessellationState = nullptr,
            .pViewportState = &defaultViewportStateCreateInfo,
            .pRasterizationState = desc.m_rasterizerState.Get() ? &desc.m_rasterizerState->GetCreateInfo() : &defaultRasterStateCreateInfo,
            .pMultisampleState = &defaultMultisampleStateCreateInfo,
            .pDepthStencilState = desc.m_depthStencilState.Get() ? &desc.m_depthStencilState->GetCreateInfo() : nullptr,
            .pColorBlendState = &blendStateCreateInfo,
            .pDynamicState = &defaultDynamicStateCreateInfo,
            .layout = desc.m_pipelineLayout->GetLayout(),
            .renderPass = VK_NULL_HANDLE,
            .subpass = 0,
            .basePipelineHandle = VK_NULL_HANDLE,
            .basePipelineIndex = -1,
        };

        VkPipeline newPipeline = VK_NULL_HANDLE;
        VkResult result = vkCreateGraphicsPipelines( VulkanDevice(), VK_NULL_HANDLE, 1, &pipelineCreateInfo, nullptr, &newPipeline );
        assert( result == VK_SUCCESS );

        m_graphicsPipeline.emplace( psoHash, newPipeline );

        return newPipeline;
    }

    VulkanResourceManager::~VulkanResourceManager()
    {
        Shutdown();
    }

    Owner<IResourceManager*> CreateVulkanResourceManager()
    {
        return new VulkanResourceManager();
    }
}
