#include "D3D11PipelineState.h"

#include "D3D11FlagConvertor.h"

namespace agl
{
	ShaderBindingsInitializer D3D11GraphicsPipelineState::GetShaderBindingsInitializer() const
	{
		ShaderBindingsInitializer initializer( nullptr );

		if ( m_vertexShader.Get() )
		{
			initializer[ShaderType::Vertex] = &m_vertexShader->GetParameterInfo();
		}

		if ( m_geometryShader.Get() )
		{
			initializer[ShaderType::Geometry] = &m_geometryShader->GetParameterInfo();
		}

		if ( m_pixelShader.Get() )
		{
			initializer[ShaderType::Pixel] = &m_pixelShader->GetParameterInfo();
		}

		return initializer;
	}

	ID3D11VertexShader* D3D11GraphicsPipelineState::VertexShader() const
	{
		return m_vertexShader.Get() ? m_vertexShader->Resource() : nullptr;
	}

	ID3D11GeometryShader* D3D11GraphicsPipelineState::GeometryShader() const
	{
		return m_geometryShader.Get() ? m_geometryShader->Resource() : nullptr;
	}

	ID3D11PixelShader* D3D11GraphicsPipelineState::PixelShader() const
	{
		return m_pixelShader.Get() ? m_pixelShader->Resource() : nullptr;
	}

	ID3D11BlendState* D3D11GraphicsPipelineState::BlendState() const
	{
		return m_blendState.Get() ? m_blendState->Resource() : nullptr;
	}

	ID3D11RasterizerState* D3D11GraphicsPipelineState::RasterizerState() const
	{
		return m_rasterizerState.Get() ? m_rasterizerState->Resource() : nullptr;
	}

	ID3D11DepthStencilState* D3D11GraphicsPipelineState::DepthStencilState() const
	{
		return m_depthStencilState.Get() ? m_depthStencilState->Resource() : nullptr;
	}

	ID3D11InputLayout* D3D11GraphicsPipelineState::InputLayout() const
	{
		return m_inputLayout.Get() ? m_inputLayout->Resource() : nullptr;
	}

	D3D11_PRIMITIVE_TOPOLOGY D3D11GraphicsPipelineState::GetPrimitiveTopology() const
	{
		return m_primitiveTopology;
	}

	uint32 D3D11GraphicsPipelineState::SampleMask() const
	{
		return m_sampleMask;
	}

	D3D11GraphicsPipelineState::D3D11GraphicsPipelineState( const GraphicsPipelineStateDesc& desc )
		: m_primitiveTopology( D3D11FlagConvertor::ConvertPrimToD3D11Prim( desc.m_primitiveType ) )
	{
		m_vertexShader =  static_cast<D3D11VertexShader*>( desc.m_vertexShader );
		m_geometryShader = static_cast<D3D11GeometryShader*>( desc.m_geometryShader );
		m_pixelShader = static_cast<D3D11PixelShader*>( desc.m_pixelShader );
		m_blendState = static_cast<D3D11BlendState*>( desc.m_blendState );
		m_rasterizerState = static_cast<D3D11RasterizerState*>( desc.m_rasterizerState );
		m_depthStencilState = static_cast<D3D11DepthStencilState*>( desc.m_depthStencilState );
		m_inputLayout = static_cast<D3D11VertexLayout*>( desc.m_vertexLayout );
	}

	void D3D11GraphicsPipelineState::FreeResource()
	{
		m_vertexShader = nullptr;
		m_geometryShader = nullptr;
		m_pixelShader = nullptr;
		m_blendState = nullptr;
		m_rasterizerState = nullptr;
		m_depthStencilState = nullptr;
		m_inputLayout = nullptr;
	}

	ShaderBindingsInitializer D3D11ComputePipelineState::GetShaderBindingsInitializer() const
	{
		ShaderBindingsInitializer initializer( nullptr );

		if ( m_computeShader.Get() != nullptr )
		{
			initializer[ShaderType::Compute] = &m_computeShader->GetParameterInfo();
		}

		return initializer;
	}

	ID3D11ComputeShader* D3D11ComputePipelineState::ComputeShader() const
	{
		return m_computeShader.Get() ? m_computeShader->Resource() : nullptr;
	}

	D3D11ComputePipelineState::D3D11ComputePipelineState( const ComputePipelineStateDesc& desc )
	{
		if ( auto cs = static_cast<D3D11ComputeShader*>( desc.m_computeShader ) )
		{
			m_computeShader = cs;
		}
	}

	void D3D11ComputePipelineState::FreeResource()
	{
		m_computeShader = nullptr;
	}
}
