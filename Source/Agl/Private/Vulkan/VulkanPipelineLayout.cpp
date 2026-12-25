#include "VulkanPipelineLayout.h"

#include "VulkanFlagConverter.h"

namespace agl
{
    VkDescriptorSetLayout VulkanPipelineLayout::GetDescriptorSetLayout() const
    {
        return m_descriptorSetLayout;
    }

    VkShaderStageFlags VulkanPipelineLayout::GetStageFlags() const
    {
        return m_stageFlags;
    }

    VkPipelineLayout VulkanPipelineLayout::GetLayout() const
    {
        return m_layout;
    }

    const std::vector<VkDescriptorPoolSize>& VulkanPipelineLayout::GetRequiredDescriptorCounts() const
    {
        return m_requiredDescriptorCounts;
    }

    VulkanPipelineLayout::VulkanPipelineLayout( const GraphicsPipelineStateDesc& desc )
    {
        m_stageFlags = 0;
        ShaderParameterInfoArray paramInfoArray;

        if ( desc.m_vertexShader )
        {
            paramInfoArray.emplace_back( ShaderType::Vertex, &desc.m_vertexShader->GetParameterInfo() );
            m_stageFlags |= VK_SHADER_STAGE_VERTEX_BIT;
        }

        if ( desc.m_geometryShader )
        {
            paramInfoArray.emplace_back( ShaderType::Geometry, &desc.m_geometryShader->GetParameterInfo() );
            m_stageFlags |= VK_SHADER_STAGE_GEOMETRY_BIT;
        }

        if ( desc.m_pixelShader )
        {
            paramInfoArray.emplace_back( ShaderType::Pixel, &desc.m_pixelShader->GetParameterInfo() );
            m_stageFlags |= VK_SHADER_STAGE_FRAGMENT_BIT;
        }

        if ( desc.m_meshShader )
        {
            paramInfoArray.emplace_back( ShaderType::Mesh, &desc.m_meshShader->GetParameterInfo() );
            m_stageFlags |= VK_SHADER_STAGE_MESH_BIT_EXT;
        }

        if ( desc.m_amplificationShader )
        {
            paramInfoArray.emplace_back( ShaderType::Amplification, &desc.m_amplificationShader->GetParameterInfo() );
            m_stageFlags |= VK_SHADER_STAGE_TASK_BIT_EXT;
        }

        ShaderResourceStatistics statistics = ShaderResourceStatistics::SurveyPipeline( desc );

        bool hasBindless = statistics.NumBindless() > 0;
        m_descriptorSetLayoutBindings.reserve( statistics.TotalBinding() + ( hasBindless ? 2 : 0 ) );

        // Do To Bindless

        for ( const auto& [type, paramInfo] : paramInfoArray )
        {
            InitializeSRV( type, *paramInfo );
        }

        for ( const auto& [type, paramInfo] : paramInfoArray )
        {
            InitializeUAV( type, *paramInfo );
        }

        for ( const auto& [type, paramInfo] : paramInfoArray )
        {
            InitializeCB( type, *paramInfo );
        }

        for ( const auto& [type, paramInfo] : paramInfoArray )
        {
            InitializeSampler( type, *paramInfo );
        }

        CalcRequiredDescriptorCounts();
    }

    VulkanPipelineLayout::VulkanPipelineLayout( const ComputePipelineStateDesc& desc )
    {
        auto computeShader = static_cast<VulkanComputeShader*>( desc.m_computeShader );
        if ( computeShader == nullptr )
        {
            return;
        }

        m_stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;

        ShaderResourceStatistics statistics = ShaderResourceStatistics::SurveyPipeline( desc );

        bool hasBindless = statistics.NumBindless() > 0;
        m_descriptorSetLayoutBindings.reserve( statistics.TotalBinding() + ( hasBindless ? 2 : 0 ) );

        const ShaderParameterInfo& paramInfo = computeShader->GetParameterInfo();
        // Do To Bindless

        InitializeSRV( ShaderType::Compute, paramInfo );
        InitializeUAV( ShaderType::Compute, paramInfo );
        InitializeCB( ShaderType::Compute, paramInfo );
        InitializeSampler( ShaderType::Compute, paramInfo );

        CalcRequiredDescriptorCounts();
    }

    void VulkanPipelineLayout::InitResource()
    {
        {
            VkDescriptorSetLayoutCreateInfo createInfo = {
                .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
                .bindingCount = static_cast<uint32>( m_descriptorSetLayoutBindings.size() ),
                .pBindings = m_descriptorSetLayoutBindings.data(),
            };

            VkResult result = vkCreateDescriptorSetLayout( VulkanDevice(), &createInfo, nullptr, &m_descriptorSetLayout );
            assert( result == VK_SUCCESS && "Fail to create descriptor set layout" );
        }

        {
            VkPipelineLayoutCreateInfo createInfo = {
                .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
                .setLayoutCount = 1,
                .pSetLayouts = &m_descriptorSetLayout,
                .pushConstantRangeCount = 0,
                .pPushConstantRanges = nullptr,
            };

            VkResult result = vkCreatePipelineLayout( VulkanDevice(), &createInfo, nullptr, &m_layout );
            assert( result == VK_SUCCESS && "Fail to create pipeline layout" );
        }
    }

    void VulkanPipelineLayout::FreeResource()
    {
        if ( m_descriptorSetLayout != VK_NULL_HANDLE )
        {
            vkDestroyDescriptorSetLayout( VulkanDevice(), m_descriptorSetLayout, nullptr );
            m_descriptorSetLayout = VK_NULL_HANDLE;
        }

        if ( m_layout != VK_NULL_HANDLE )
        {
            vkDestroyPipelineLayout( VulkanDevice(), m_layout, nullptr );
            m_layout = VK_NULL_HANDLE;
        }
    }

    void VulkanPipelineLayout::InitializeSRV( ShaderType shaderType, const ShaderParameterInfo& paramInfo )
    {
        for ( const ShaderParameter& srvParam : paramInfo.m_srvs )
        {
            m_descriptorSetLayoutBindings.emplace_back(
                VkDescriptorSetLayoutBinding{
                    .binding = srvParam.m_bindPoint,
                    .descriptorType = VulkanFlagConverter::ConvertToDescriptorType( srvParam.m_type, srvParam.m_access ),
                    .descriptorCount = 1,
                    .stageFlags = VulkanFlagConverter::ConvertToShaderStage( shaderType ),
                    .pImmutableSamplers = nullptr,
                });
        }
    }

    void VulkanPipelineLayout::InitializeUAV( ShaderType shaderType, const ShaderParameterInfo& paramInfo )
    {
        for ( const ShaderParameter& uavParam : paramInfo.m_uavs )
        {
            m_descriptorSetLayoutBindings.emplace_back(
                VkDescriptorSetLayoutBinding{
                    .binding = uavParam.m_bindPoint,
                    .descriptorType = VulkanFlagConverter::ConvertToDescriptorType( uavParam.m_type, uavParam.m_access ),
                    .descriptorCount = 1,
                    .stageFlags = VulkanFlagConverter::ConvertToShaderStage( shaderType ),
                    .pImmutableSamplers = nullptr,
                });
        }
    }

    void VulkanPipelineLayout::InitializeCB( ShaderType shaderType, const ShaderParameterInfo& paramInfo )
    {
        for ( const ShaderParameter& globalCBParam : paramInfo.m_globalCb )
        {
            m_descriptorSetLayoutBindings.emplace_back(
                VkDescriptorSetLayoutBinding{
                    .binding = globalCBParam.m_bindPoint,
                    .descriptorType = VulkanFlagConverter::ConvertToDescriptorType( globalCBParam.m_type, globalCBParam.m_access ),
                    .descriptorCount = 1,
                    .stageFlags = VulkanFlagConverter::ConvertToShaderStage( shaderType ),
                    .pImmutableSamplers = nullptr,
                });
        }

        for ( const ShaderParameter& constantBufferParam : paramInfo.m_cbvs )
        {
            m_descriptorSetLayoutBindings.emplace_back(
                VkDescriptorSetLayoutBinding{
                    .binding = constantBufferParam.m_bindPoint,
                    .descriptorType = VulkanFlagConverter::ConvertToDescriptorType( constantBufferParam.m_type, constantBufferParam.m_access ),
                    .descriptorCount = 1,
                    .stageFlags = VulkanFlagConverter::ConvertToShaderStage( shaderType ),
                    .pImmutableSamplers = nullptr,
                });
        }
    }

    void VulkanPipelineLayout::InitializeSampler( ShaderType shaderType, const ShaderParameterInfo& paramInfo )
    {
        for ( const ShaderParameter& samplerParam : paramInfo.m_samplers )
        {
            m_descriptorSetLayoutBindings.emplace_back(
                VkDescriptorSetLayoutBinding{
                    .binding = samplerParam.m_bindPoint,
                    .descriptorType = VulkanFlagConverter::ConvertToDescriptorType( samplerParam.m_type, samplerParam.m_access ),
                    .descriptorCount = 1,
                    .stageFlags = VulkanFlagConverter::ConvertToShaderStage( shaderType ),
                    .pImmutableSamplers = nullptr,
                });
        }
    }

    void VulkanPipelineLayout::CalcRequiredDescriptorCounts()
    {
        RenderFrameMap<VkDescriptorType, uint32> descriptorCounts;

        for ( const VkDescriptorSetLayoutBinding& binding : m_descriptorSetLayoutBindings )
        {
            descriptorCounts[binding.descriptorType] += binding.descriptorCount;
        }

        m_requiredDescriptorCounts.reserve( descriptorCounts.size() );
        for ( const auto& [descriptorType, maxSize] : descriptorCounts )
        {
            m_requiredDescriptorCounts.emplace_back( descriptorType, maxSize );
        }
    }
}
