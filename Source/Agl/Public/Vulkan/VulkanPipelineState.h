#pragma once

#include "PipelineState.h"
#include "VulkanBlendState.h"
#include "VulkanDepthStencilState.h"
#include "VulkanRasterizerState.h"
#include "VulkanShaders.h"
#include "VulkanVertexLayout.h"

namespace agl
{
    struct VulkanGraphicsPipelineStateDesc
    {
        RefHandle<VulkanPipelineLayout> m_pipelineLayout;
        RefHandle<VulkanVertexShader> m_vertexShader;
        // Reserved
        // RefHandle<D3D12VertexShader> m_hullShader;
        // RefHandle<D3D12VertexShader> m_domainShader;
        RefHandle<VulkanGeometryShader> m_geometryShader;
        RefHandle<VulkanPixelShader> m_pixelShader;
        RefHandle<VulkanMeshShader> m_meshShader;
        RefHandle<VulkanAmplificationShader> m_amplificationShader;
        RefHandle<VulkanBlendState> m_blendState;
        RefHandle<VulkanRasterizerState> m_rasterizerState;
        RefHandle<VulkanDepthStencilState> m_depthStencilState;
        RefHandle<VulkanVertexLayout> m_vertexLayout;
        ResourcePrimitive m_primitiveType;
    };

    class VulkanGraphicsPipelineState final : public GraphicsPipelineState
    {
    public:
        virtual ShaderBindingsInitializer GetShaderBindingsInitializer() const override;

        const VulkanGraphicsPipelineStateDesc& GetDesc() const;

        explicit VulkanGraphicsPipelineState( const GraphicsPipelineStateDesc& desc );
        VulkanGraphicsPipelineState( const VulkanGraphicsPipelineState& ) = delete;
        VulkanGraphicsPipelineState( VulkanGraphicsPipelineState&& ) = delete;
        VulkanGraphicsPipelineState& operator=( const VulkanGraphicsPipelineState& ) = delete;
        VulkanGraphicsPipelineState& operator=( VulkanGraphicsPipelineState&& ) = delete;

    private:
        virtual void InitResource() override;
        virtual void FreeResource() override;

        VulkanGraphicsPipelineStateDesc m_desc = {};
    };

    class VulkanComputePipelineState final : public ComputePipelineState
    {
    public:
        ShaderBindingsInitializer GetShaderBindingsInitializer() const override;

        VulkanPipelineLayout& GetPipelineLayout() const;
        VulkanComputeShader& GetComputeShader() const;

        VulkanComputePipelineState( const ComputePipelineStateDesc& desc );
        VulkanComputePipelineState( const VulkanComputePipelineState& ) = delete;
        VulkanComputePipelineState( VulkanComputePipelineState&& ) = delete;
        VulkanComputePipelineState& operator=( const VulkanComputePipelineState& ) = delete;
        VulkanComputePipelineState& operator=( VulkanComputePipelineState&& ) = delete;

    private:
        virtual void InitResource() override;
        virtual void FreeResource() override;

    private:
        RefHandle<VulkanPipelineLayout> m_pipelineLayout;
        RefHandle<VulkanComputeShader> m_computeShader;
    };
}
