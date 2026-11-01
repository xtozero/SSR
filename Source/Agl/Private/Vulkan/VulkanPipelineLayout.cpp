#include "VulkanPipelineLayout.h"

namespace agl
{
    VkPipelineLayout VulkanPipelineLayout::GetLayout() const
    {
        return m_layout;
    }

    VulkanPipelineLayout::VulkanPipelineLayout( const GraphicsPipelineStateDesc& desc )
    {
        ShaderParameterInfoArray paramInfoArray;

        if ( desc.m_vertexShader )
        {
            paramInfoArray.emplace_back( ShaderType::Vertex, &desc.m_vertexShader->GetParameterInfo() );
        }

        if ( desc.m_geometryShader )
        {
            paramInfoArray.emplace_back( ShaderType::Geometry, &desc.m_geometryShader->GetParameterInfo() );
        }

        if ( desc.m_piexlShader )
        {
            paramInfoArray.emplace_back( ShaderType::Pixel, &desc.m_piexlShader->GetParameterInfo() );
        }

        if ( desc.m_meshShader )
        {
            paramInfoArray.emplace_back( ShaderType::Mesh, &desc.m_meshShader->GetParameterInfo() );
        }

        if ( desc.m_amplificationShader )
        {
            paramInfoArray.emplace_back( ShaderType::Amplification, &desc.m_amplificationShader->GetParameterInfo() );
        }

        ShaderResourceStatistics statistics = ShaderResourceStatistics::SurveyPipeline( desc );

        bool hasBindless = statistics.NumBindless() > 0;
        m_descriptorSetLayoutBindings.reserve( hasBindless ? ( statistics.TotalBinding() + 2 ) : statistics.NumResourceCategory() );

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
                    //.descriptorType = ,
                    .descriptorCount = 1,
                    // .stageFlags = ,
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
                    //.descriptorType = ,
                    .descriptorCount = 1,
                    // .stageFlags = ,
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
                    .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                    .descriptorCount = 1,
                    // .stageFlags = ,
                    .pImmutableSamplers = nullptr,
                });
        }

        for ( const ShaderParameter& constantBufferParam : paramInfo.m_cbvs )
        {
            m_descriptorSetLayoutBindings.emplace_back(
                VkDescriptorSetLayoutBinding{
                    .binding = constantBufferParam.m_bindPoint,
                    .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                    .descriptorCount = 1,
                    // .stageFlags = ,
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
                    .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER,
                    .descriptorCount = 1,
                    // .stageFlags = ,
                    .pImmutableSamplers = nullptr,
                });
        }
    }
}
