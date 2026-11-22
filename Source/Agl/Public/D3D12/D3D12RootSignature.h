#pragma once

#include "GraphicsApiResource.h"
#include "Memory/InlineMemoryAllocator.h"
#include "SizedTypes.h"

#include <d3d12.h>

namespace agl
{
	class ComputePipelineStateDesc;
	class D3D12RaytracingShaderTable;
	class GraphicsPipelineStateDesc;
	class Shader;
	class ShaderParameterInfo;

	class D3D12RootSignature final : public BindingLayoutObject
	{
	public:
		ID3D12RootSignature* Resource() const;

		explicit D3D12RootSignature( const GraphicsPipelineStateDesc& desc );
		explicit D3D12RootSignature( const ComputePipelineStateDesc& desc );
		explicit D3D12RootSignature( const D3D12RaytracingShaderTable& shaderTable );

	private:
		virtual void InitResource() override;
		virtual void FreeResource() override;

		void InitializeSRV( ShaderType shaderType, const ShaderParameterInfo& paramInfo );
		void InitializeUAV( ShaderType shaderType, const ShaderParameterInfo& paramInfo );
		void InitializeCB( ShaderType shaderType, const ShaderParameterInfo& paramInfo );
		void InitializeSampler( ShaderType shaderType, const ShaderParameterInfo& paramInfo );

		using ShaderParameterInfoArray = std::vector<std::pair<ShaderType, const ShaderParameterInfo*>, InlineAllocator<std::pair<ShaderType, const ShaderParameterInfo*>, NumNonRTShaderTypes<uint32>>>;
		void InitializeForBindless( ShaderParameterInfoArray& paramInfoArray );

		ID3D12RootSignature* m_rootSignature = nullptr;
		D3D12_ROOT_SIGNATURE_DESC m_d3dDesc = {};
		std::vector<D3D12_ROOT_PARAMETER> m_parameters;
		std::vector<D3D12_DESCRIPTOR_RANGE> m_descritorRange;
	};
}
