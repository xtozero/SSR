#include "VulkanPipelineState.h"

namespace agl
{
    ShaderBindingsInitializer VulkanGraphicsPipelineState::GetShaderBindingsInitializer() const
    {
        // ToDO
        ShaderBindingsInitializer initializer( m_desc.m_pipelineLayout.Get() );

        if ( m_desc.m_vertexShader.Get() )
        {
            initializer[ShaderType::Vertex] = &m_desc.m_vertexShader->GetParameterInfo();
        }

        if ( m_desc.m_geometryShader.Get() )
        {
            initializer[ShaderType::Geometry] = &m_desc.m_geometryShader->GetParameterInfo();
        }

        if ( m_desc.m_pixelShader.Get() )
        {
            initializer[ShaderType::Pixel] = &m_desc.m_pixelShader->GetParameterInfo();
        }

        if ( m_desc.m_meshShader.Get() )
        {
            initializer[ShaderType::Mesh] = &m_desc.m_meshShader->GetParameterInfo();
        }

        if ( m_desc.m_amplificationShader.Get() )
        {
            initializer[ShaderType::Amplification] = &m_desc.m_amplificationShader->GetParameterInfo();
        }

        return initializer;
    }

    const VulkanGraphicsPipelineStateDesc& VulkanGraphicsPipelineState::GetDesc() const
    {
        return m_desc;
    }

    VulkanGraphicsPipelineState::VulkanGraphicsPipelineState( const GraphicsPipelineStateDesc& desc )
    {
        m_desc = {
            .m_pipelineLayout = new VulkanPipelineLayout( desc ),
            .m_vertexShader = static_cast<VulkanVertexShader*>( desc.m_vertexShader ),
            .m_geometryShader = static_cast<VulkanGeometryShader*>( desc.m_geometryShader ),
            .m_pixelShader = static_cast<VulkanPixelShader*>( desc.m_pixelShader ),
            .m_meshShader = static_cast<VulkanMeshShader*>( desc.m_meshShader ),
            .m_amplificationShader = static_cast<VulkanAmplificationShader*>( desc.m_amplificationShader ),
            .m_blendState = static_cast<VulkanBlendState*>( desc.m_blendState ),
            .m_rasterizerState = static_cast<VulkanRasterizerState*>( desc.m_rasterizerState ),
            .m_depthStencilState = static_cast<VulkanDepthStencilState*>( desc.m_depthStencilState ),
            .m_vertexLayout = static_cast<VulkanVertexLayout*>( desc.m_vertexLayout ),
            .m_primitiveType = desc.m_primitiveType,
        };
    }

    void VulkanGraphicsPipelineState::InitResource()
    {
        m_desc.m_pipelineLayout->Init();
    }

    void VulkanGraphicsPipelineState::FreeResource()
    {
        m_desc.m_pipelineLayout->Free();
    }

    ShaderBindingsInitializer VulkanComputePipelineState::GetShaderBindingsInitializer() const
    {
        ShaderBindingsInitializer initializer( m_pipelineLayout.Get() );

        if ( m_computeShader.Get() != nullptr )
        {
            initializer[ShaderType::Compute] = &m_computeShader->GetParameterInfo();
        }

        return initializer;
    }

    VulkanPipelineLayout& VulkanComputePipelineState::GetPipelineLayout() const
    {
        return *m_pipelineLayout.Get();
    }

    VulkanComputeShader& VulkanComputePipelineState::GetComputeShader() const
    {
        return *m_computeShader.Get();
    }

    VulkanComputePipelineState::VulkanComputePipelineState( const ComputePipelineStateDesc& desc )
        : m_computeShader( static_cast<VulkanComputeShader*>( desc.m_computeShader ) )
    {
        m_pipelineLayout = new VulkanPipelineLayout( desc );
    }

    void VulkanComputePipelineState::InitResource()
    {
        m_pipelineLayout->Init();
    }

    void VulkanComputePipelineState::FreeResource()
    {
        m_pipelineLayout->Free();
    }
}
