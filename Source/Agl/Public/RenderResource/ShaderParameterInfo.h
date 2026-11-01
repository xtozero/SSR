#pragma once

#include "Archive.h"
#include "ArchiveUtility.h"
#include "HashUtil.h"
#include "ShaderParameterMap.h"
#include "SizedTypes.h"

#include <array>
#include <ranges>
#include <vector>

namespace agl
{
	class ShaderParameterInfo
	{
	public:
		std::vector<ShaderParameter> m_cbvs;
		std::vector<ShaderParameter> m_globalCb;
		std::vector<ShaderParameter> m_srvs;
		std::vector<ShaderParameter> m_uavs;
		std::vector<ShaderParameter> m_samplers;
		std::vector<ShaderParameter> m_bindless;

		size_t GetHash() const
		{
			static size_t typeHash = typeid( ShaderParameterInfo ).hash_code();
			size_t hash = typeHash;

			for ( const auto& param : m_cbvs )
			{
				HashCombine( hash, param.GetHash() );
			}

			for ( const auto& param : m_globalCb )
			{
				HashCombine( hash, param.GetHash() );
			}

			for ( const auto& param : m_srvs )
			{
				HashCombine( hash, param.GetHash() );
			}

			for ( const auto& param : m_uavs )
			{
				HashCombine( hash, param.GetHash() );
			}

			for ( const auto& param : m_samplers )
			{
				HashCombine( hash, param.GetHash() );
			}

			for ( const auto& param : m_bindless )
			{
				HashCombine( hash, param.GetHash() );
			}

			return hash;
		}

		void Clear()
		{
			m_cbvs.clear();
			m_globalCb.clear();
			m_srvs.clear();
			m_uavs.clear();
			m_samplers.clear();
			m_bindless.clear();
		}

		void Merge( std::set<ShaderParameter>& OutShaderParameterSet ) const
		{
			for ( const auto& param : m_cbvs )
			{
				OutShaderParameterSet.emplace( param );
			}

			for ( const auto& param : m_globalCb )
			{
				OutShaderParameterSet.emplace( param );
			}

			for ( const auto& param : m_srvs )
			{
				OutShaderParameterSet.emplace( param );
			}

			for ( const auto& param : m_uavs )
			{
				OutShaderParameterSet.emplace( param );
			}

			for ( const auto& param : m_samplers )
			{
				OutShaderParameterSet.emplace( param );
			}

			for ( const auto& param : m_bindless )
			{
				OutShaderParameterSet.emplace( param );
			}
		}

		friend bool operator==( const ShaderParameterInfo& lhs, const ShaderParameterInfo& rhs )
		{
			return lhs.m_cbvs == rhs.m_cbvs
				&& lhs.m_globalCb == rhs.m_globalCb
				&& lhs.m_srvs == rhs.m_srvs 
				&& lhs.m_uavs == rhs.m_uavs 
				&& lhs.m_samplers == rhs.m_samplers 
				&& lhs.m_bindless == rhs.m_bindless;
		}

		friend Archive& operator<<( Archive& ar, ShaderParameterInfo& shaderParamInfo )
		{
			ar << shaderParamInfo.m_cbvs;
			ar << shaderParamInfo.m_globalCb;
			ar << shaderParamInfo.m_srvs;
			ar << shaderParamInfo.m_uavs;
			ar << shaderParamInfo.m_samplers;
			ar << shaderParamInfo.m_bindless;

			return ar;
		}
	};

	inline void AddShaderParameter( ShaderParameterInfo& outParameterInfo, const ShaderParameter& parameter )
	{
		const auto parameterType = parameter.m_type;
		const auto parameterAccess = parameter.m_access;
		bool isViewResource = IsViewResourceType( parameterType );
		if ( parameterType == ShaderParameterType::ConstantBuffer )
		{
			if ( parameter.IsGlobalCbBindPoint() )
			{
				outParameterInfo.m_globalCb.emplace_back( parameter );
			}
			else
			{
				outParameterInfo.m_cbvs.emplace_back( parameter );
			}
		}
		else if ( parameterType == ShaderParameterType::ConstantBufferValue )
		{
			// Do Nothing
		}
		else if ( isViewResource && ( parameterAccess == ShaderParameterAccess::ReadOnly ) )
		{
			outParameterInfo.m_srvs.emplace_back( parameter );
		}
		else if ( isViewResource && ( parameterAccess == ShaderParameterAccess::ReadWrite ) )
		{
			outParameterInfo.m_uavs.emplace_back( parameter );
		}
		else if ( parameterType == ShaderParameterType::Sampler )
		{
			outParameterInfo.m_samplers.emplace_back( parameter );
		}
		else if ( parameterType == ShaderParameterType::Bindless )
		{
			outParameterInfo.m_bindless.emplace_back( parameter );
		}
		else
		{
			assert( false && "Invalid shader parameter type" );
		}
	}

	inline void BuildShaderParameterInfo( const std::map<Name, ShaderParameter>& parameterMap, ShaderParameterInfo& parameterInfo )
	{
		constexpr auto numShaderParameterType = static_cast<int32>( ShaderParameterType::Count );
		size_t numCb = 0;
		size_t numSRV = 0;
		size_t numUAV = 0;
		size_t numSampler = 0;
		size_t numBindless = 0;
		for ( const auto& shaderParameter : parameterMap | std::views::values )
		{
			auto type = shaderParameter.m_type;
			auto access = shaderParameter.m_access;

			if ( type == ShaderParameterType::ConstantBuffer )
			{
				++numCb;
			}
			else if ( type == ShaderParameterType::Sampler )
			{
				++numSampler;
			}
			else if ( type == ShaderParameterType::Bindless )
			{
				++numBindless;
			}
			else if ( type == ShaderParameterType::Texture
				|| type == ShaderParameterType::Buffer
				|| type == ShaderParameterType::TexelBuffer )
			{
				if ( access == ShaderParameterAccess::ReadOnly )
				{
					++numSRV;
				}
				else if ( access == ShaderParameterAccess::ReadWrite )
				{
					++numUAV;
				}
			}
		}

		parameterInfo.m_cbvs.reserve( numCb );
		parameterInfo.m_srvs.reserve( numSRV );
		parameterInfo.m_uavs.reserve( numUAV );
		parameterInfo.m_samplers.reserve( numSampler);
		parameterInfo.m_bindless.reserve( numBindless );

		for ( const auto& shaderParameter : parameterMap | std::views::values )
		{
			AddShaderParameter( parameterInfo, shaderParameter );
		}
	}
}