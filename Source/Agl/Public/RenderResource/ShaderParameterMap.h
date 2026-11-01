#pragma once

#include "GraphicsApiResource.h"
#include "LibraryTool/Common.h"
#include "NameTypes.h"
#include "ShaderResource.h"
#include "SizedTypes.h"

#include <map>

class Archive;

namespace agl
{
	enum class ShaderParameterType : int8
	{
		Unknown = -1,
		ConstantBuffer,
		ConstantBufferValue,
		Texture,
		Buffer,
		TexelBuffer,
		Sampler,
		Bindless,
		Count
	};

	enum class ShaderParameterAccess : int8
	{
		Unknown = -1,
		ReadOnly,
		ReadWrite,
		Count
	};

	class ShaderParameterMap;

	class ShaderParameter final
	{
	public:
		ShaderType m_shader = ShaderType::None;
		ShaderParameterType m_type = ShaderParameterType::Unknown;
		ShaderParameterAccess m_access = ShaderParameterAccess::Unknown;
		uint32 m_bindPoint = 0;
		uint32 m_space = 0;
		uint32 m_offset = 0;
		uint32 m_sizeInByte = 0;

		AGL_DLL size_t GetHash() const;
		AGL_DLL void Bind( const ShaderParameterMap& parameterMap, Name variableName );

		AGL_DLL bool IsGlobalCbBindPoint() const;

		friend AGL_DLL Archive& operator<<( Archive& ar, ShaderParameter& shaderParam );

		friend bool operator<( const ShaderParameter& lhs, const ShaderParameter& rhs )
		{
			auto lVariable = std::tie( lhs.m_shader, lhs.m_type, lhs.m_access, lhs.m_bindPoint, lhs.m_space, lhs.m_offset, lhs.m_sizeInByte );
			auto rVariable = std::tie( rhs.m_shader, rhs.m_type, rhs.m_access, rhs.m_bindPoint, rhs.m_space, rhs.m_offset, rhs.m_sizeInByte );

			return lVariable < rVariable;
		}

		friend bool operator==( const ShaderParameter& lhs, const ShaderParameter& rhs )
		{
			auto lVariable = std::tie( lhs.m_shader, lhs.m_type, lhs.m_access, lhs.m_bindPoint, lhs.m_space, lhs.m_offset, lhs.m_sizeInByte );
			auto rVariable = std::tie( rhs.m_shader, rhs.m_type, rhs.m_access, rhs.m_bindPoint, rhs.m_space, rhs.m_offset, rhs.m_sizeInByte );

			return lVariable == rVariable;
		}

		ShaderParameter() = default;
		AGL_DLL ShaderParameter( ShaderType shader, ShaderParameterType type, ShaderParameterAccess access, uint32 bindPoint, uint32 space, uint32 offset, uint32 sizeInByte );
		AGL_DLL ShaderParameter( const ShaderParameterMap& parameterMap, const char* variableName );
	};

	class ShaderParameterMap final
	{
	public:
		void AddParameter( const char* variableName, ShaderType shader, ShaderParameterType type, ShaderParameterAccess access, uint32 bindPoint, uint32 space, uint32 offset, uint32 sizeInByte )
		{
			m_parameters.emplace( variableName, ShaderParameter{ shader, type, access, bindPoint, space, offset, sizeInByte } );
		}

		void AddParameter( const char* variableName, const ShaderParameter& parameter )
		{
			m_parameters.emplace( variableName, parameter );
		}

		const std::map<Name, ShaderParameter>& GetParameterMap() const
		{
			return m_parameters;
		}

		std::map<Name, ShaderParameter>& GetParameterMap()
		{
			return m_parameters;
		}

		AGL_DLL ShaderParameter GetParameter( Name name ) const;

		uint32 Size() const
		{
			return static_cast<uint32>( m_parameters.size() );
		}

		void Clear()
		{
			m_parameters.clear();
		}

		friend AGL_DLL Archive& operator<<( Archive& ar, ShaderParameterMap& shaderParamMap );

	private:
		std::map<Name, ShaderParameter> m_parameters;
	};

	AGL_FUNC_DLL bool IsViewResourceType( ShaderParameterType type );
}
