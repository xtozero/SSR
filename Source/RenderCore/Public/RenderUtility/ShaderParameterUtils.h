#pragma once

#include "Buffer.h"
#include "GraphicsPipelineState.h"
#include "ICommandList.h"
#include "ShaderBindings.h"
#include "ShaderParameterMap.h"
#include "Texture.h"

namespace rendercore
{
	inline void BindResource( agl::ShaderBindings& bindings, const agl::ShaderParameter& parameter, agl::Buffer* buffer )
	{
		agl::SingleShaderBindings singleBinding = bindings.GetSingleShaderBindings( parameter.m_shader );
		if ( singleBinding.GetShaderType() == agl::ShaderType::None )
		{
			return;
		}

		if ( parameter.m_type == agl::ShaderParameterType::ConstantBuffer )
		{
			singleBinding.AddConstantBuffer( parameter, buffer );
		}
		else if ( agl::IsViewResourceType( parameter.m_type ) )
		{
			if ( parameter.m_access == agl::ShaderParameterAccess::ReadOnly )
			{
				singleBinding.AddSRV( parameter, buffer ? buffer->SRV() : nullptr );
			}
			else if ( parameter.m_access == agl::ShaderParameterAccess::ReadWrite )
			{
				singleBinding.AddUAV( parameter, buffer ? buffer->UAV() : nullptr );
			}
			else
			{
				assert( false && "Invalid parameter access" );
			}
		}
		else if ( parameter.m_type == agl::ShaderParameterType::Bindless )
		{
			singleBinding.AddBindless( parameter, buffer ? buffer->SRV() : nullptr );
		}
		else
		{
			assert( false && "Invalid parameter type" );
		}
	}

	inline void BindResource( agl::ShaderBindings& bindings, const agl::ShaderParameter& parameter, agl::Texture* texture, uint32 mipSlice = 0 )
	{
		agl::SingleShaderBindings singleBinding = bindings.GetSingleShaderBindings( parameter.m_shader );
		if ( singleBinding.GetShaderType() == agl::ShaderType::None )
		{
			return;
		}

		if ( agl::IsViewResourceType( parameter.m_type ) )
		{
			if ( parameter.m_access == agl::ShaderParameterAccess::ReadOnly )
			{
				singleBinding.AddSRV( parameter, texture ? texture->SRV() : nullptr );
			}
			else if ( parameter.m_access == agl::ShaderParameterAccess::ReadWrite )
			{
				singleBinding.AddUAV( parameter, texture ? texture->UAV( mipSlice ) : nullptr );
			}
			else
			{
				assert( false && "Invalid parameter access" );
			}
		}
		else if ( parameter.m_type == agl::ShaderParameterType::Bindless )
		{
			singleBinding.AddBindless( parameter, texture ? texture->SRV() : nullptr );
		}
		else
		{
			assert( false && "Invalid parameter type" );
		}
	}

	inline void BindResource( agl::ShaderBindings& bindings, const agl::ShaderParameter& parameter, SamplerState& samplerState )
	{
		agl::SingleShaderBindings singleBinding = bindings.GetSingleShaderBindings( parameter.m_shader );
		if ( singleBinding.GetShaderType() == agl::ShaderType::None )
		{
			return;
		}

		switch ( parameter.m_type )
		{
		case agl::ShaderParameterType::Sampler:
			[[fallthrough]];
		case agl::ShaderParameterType::Bindless:
			singleBinding.AddSampler( parameter, samplerState.Resource() );
			break;
		default:
			assert( false && "Invalid parameter type" );
			break;
		}
	}

	inline void BindResource( agl::ShaderBindings& bindings, const agl::ShaderParameter& parameter, std::nullptr_t )
	{
		agl::SingleShaderBindings singleBinding = bindings.GetSingleShaderBindings( parameter.m_shader );
		if ( singleBinding.GetShaderType() == agl::ShaderType::None )
		{
			return;
		}

		if ( parameter.m_type == agl::ShaderParameterType::ConstantBuffer )
		{
			singleBinding.AddConstantBuffer( parameter, nullptr );
		}
		else if ( agl::IsViewResourceType( parameter.m_type ) )
		{
			if ( parameter.m_access == agl::ShaderParameterAccess::ReadOnly )
			{
				singleBinding.AddSRV( parameter, nullptr );
			}
			else if ( parameter.m_access == agl::ShaderParameterAccess::ReadWrite )
			{
				singleBinding.AddUAV( parameter, nullptr );
			}
			else
			{
				assert( false && "Invalid parameter access" );
			}
		}
		else if ( parameter.m_type == agl::ShaderParameterType::Sampler )
		{
			singleBinding.AddSampler( parameter, nullptr );
		}
		else if ( parameter.m_type == agl::ShaderParameterType::Bindless )
		{
			singleBinding.AddBindless( parameter, nullptr );
		}
		else
		{
			assert( false && "Invalid parameter type" );
		}
	}

	template <typename CommandList, typename ValueType>
	void SetShaderValue( CommandList& commandList, const agl::ShaderParameter& parameter, const ValueType& value )
	{
		if ( parameter.m_shader == agl::ShaderType::None )
		{
			return;
		}

		assert( parameter.IsGlobalCbBindPoint() );
		assert( parameter.m_type == agl::ShaderParameterType::ConstantBufferValue );
		commandList.SetShaderValue( parameter, &value );
	}
}

#define DECLARE_SHADER_PARAM( paramName ) \
public:	\
	const agl::ShaderParameter& paramName##() const \
	{ \
		return m_shaderParam##paramName; \
	} \
private: \
	agl::ShaderParameter m_shaderParam##paramName{ GetShader()->ParameterMap(), #paramName }