#pragma once

#include "GraphicsApiResource.h"
#include "LibraryTool/Common.h"
#include "RefHandle.h"
#include "SizedTypes.h"

#include <string>

namespace agl
{
	class ComputePipelineStateDesc;
	class GraphicsPipelineStateDesc;
	class Shader;
	class ShaderParameterInfo;

	enum class ShaderType : int8
	{
		None = -1,

		Vertex,
		Hull,
		Domain,
		Geometry,
		Pixel,
		Compute,
		Mesh,
		Amplification,

		RayGen,
		Intersection,
		AnyHit,
		ClosestHit,
		Miss,
		Callable,

		Count,
		NonRaytracingCount = Amplification + 1,
	};

	template <typename T> requires std::is_integral_v<T>
	constexpr T NumShaderTypes = static_cast<T>( ShaderType::Count );

	template <typename T> requires std::is_integral_v<T>
	constexpr T NumNonRTShaderTypes = static_cast<T>( ShaderType::NonRaytracingCount );

	AGL_FUNC_DLL const char* ToString( ShaderType shaderType );

	bool IsRaytracingShader( ShaderType shaderType );

	class ShaderResourceStatistics
	{
	public:
		static ShaderResourceStatistics SurveyShaderParamInfo( const ShaderParameterInfo& paramInfo );
		static ShaderResourceStatistics SurveyPipeline( const GraphicsPipelineStateDesc& desc );
		static ShaderResourceStatistics SurveyPipeline( const ComputePipelineStateDesc& desc );

		uint32 NumSRV() const;
		uint32 NumUAV() const;
		uint32 NumCB() const;
		uint32 NumSampler() const;
		uint32 NumBindless() const;
		uint32 TotalBinding() const;
		uint32 NumResourceCategory() const;

		ShaderResourceStatistics() = default;
		ShaderResourceStatistics( uint32 numSRV, uint32 numUAV, uint32 numCB, uint32 numSampler, uint32 hasBindless ) noexcept;
		ShaderResourceStatistics& operator+=( const ShaderResourceStatistics& other );

	private:
		static ShaderResourceStatistics SurveyShader( const Shader& shader );

		uint32 m_numSRV = 0;
		uint32 m_numUAV = 0;
		uint32 m_numCB = 0;
		uint32 m_numSampler = 0;
		uint32 m_numBindless = 0;
	};

	class Shader : public GraphicsApiResource
	{
	public:
		const void* ByteCode() const { return m_byteCode; }
		size_t ByteCodeSize() const { return m_byteCodeSize; }

		const ShaderParameterInfo& GetParameterInfo() const
		{
			return *m_parameterInfo;
		}

		AGL_DLL void UpdateByteCodeAndParameterInfo( const void* byteCode, size_t byteCodeSize, const ShaderParameterInfo& paramInfo );

		Shader( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
			: m_byteCodeSize( byteCodeSize )
			, m_entryPoint( entryPoint )
			, m_parameterInfo( &paramInfo )
		{
			m_byteCode = new uint8[m_byteCodeSize];
			std::memcpy( m_byteCode, byteCode, m_byteCodeSize );
		}

		virtual ~Shader() override
		{
			delete[] m_byteCode;
		}

		Shader( const Shader& ) = delete;
		Shader( Shader&& other ) = default;
		Shader& operator=( const Shader& ) = delete;
		Shader& operator=( Shader&& other ) = default;

	protected:
		uint8* m_byteCode = nullptr;
		size_t m_byteCodeSize = 0;
		std::string m_entryPoint;
		const ShaderParameterInfo* m_parameterInfo = nullptr;
	};

	class VertexShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<VertexShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class GeometryShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<GeometryShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class PixelShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<PixelShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class ComputeShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<ComputeShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class MeshShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<MeshShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class AmplificationShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<AmplificationShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class RayGenerationShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<RayGenerationShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class IntersectionShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<IntersectionShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class AnyHitShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<AnyHitShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class ClosestHitShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<ClosestHitShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class MissShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<MissShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	class CallableShader : public Shader
	{
	public:
		AGL_DLL static RefHandle<CallableShader> Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo );

		using Shader::Shader;
	};

	// bIdx: bindless index
	constexpr std::string_view BindlessIndexTag( "bidx_" );
}