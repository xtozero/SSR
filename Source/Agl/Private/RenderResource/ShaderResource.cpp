#include "ShaderResource.h"

#include "InterfaceFactories.h"
#include "IResourceManager.h"

namespace agl
{
	const char* ToString( ShaderType shaderType )
	{
		const char* shaderTypeStr[] = {
			"VS",
			"HS",
			"DS",
			"GS",
			"PS",
			"CS",
			"MS",
			"AS",
			"RayGen",
			"Intersection",
			"AnyHit",
			"ClosestHit",
			"Miss",
			"Callable",
		};

		return shaderTypeStr[static_cast<uint32>( shaderType )];
	}

	bool IsRaytracingShader( ShaderType shaderType )
	{
		return shaderType == ShaderType::RayGen
			|| shaderType == ShaderType::Intersection
			|| shaderType == ShaderType::AnyHit
			|| shaderType == ShaderType::ClosestHit
			|| shaderType == ShaderType::Miss
			|| shaderType == ShaderType::Callable;
	}

	ShaderResourceStatistics ShaderResourceStatistics::SurveyShaderParamInfo( const ShaderParameterInfo& paramInfo )
	{
		return { static_cast<uint32>( paramInfo.m_srvs.size() )
			, static_cast<uint32>( paramInfo.m_uavs.size() )
			, static_cast<uint32>( paramInfo.m_cbvs.size() )
			, static_cast<uint32>( paramInfo.m_samplers.size() )
			, static_cast<uint32>( paramInfo.m_bindless.size() ) };
	}

	ShaderResourceStatistics ShaderResourceStatistics::SurveyPipeline( const GraphicsPipelineStateDesc& desc )
	{
		ShaderResourceStatistics statistics;

		if ( desc.m_vertexShader )
		{
			statistics += SurveyShader( *desc.m_vertexShader );
		}

		if ( desc.m_geometryShader )
		{
			statistics += SurveyShader( *desc.m_geometryShader );
		}

		if ( desc.m_piexlShader )
		{
			statistics += SurveyShader( *desc.m_piexlShader );
		}

		if ( desc.m_meshShader )
		{
			statistics += SurveyShader( *desc.m_meshShader );
		}

		if ( desc.m_amplificationShader )
		{
			statistics += SurveyShader( *desc.m_amplificationShader );
		}

		return statistics;
	}

	ShaderResourceStatistics ShaderResourceStatistics::SurveyPipeline( const ComputePipelineStateDesc& desc )
	{
		if ( desc.m_computeShader )
		{
			return SurveyShader( *desc.m_computeShader );
		}

		return {};
	}

	uint32 ShaderResourceStatistics::NumSRV() const
	{
		return m_numSRV;
	}

	uint32 ShaderResourceStatistics::NumUAV() const
	{
		return m_numUAV;
	}

	uint32 ShaderResourceStatistics::NumCB() const
	{
		return m_numCB;
	}

	uint32 ShaderResourceStatistics::NumSampler() const
	{
		return m_numSampler;
	}

	uint32 ShaderResourceStatistics::NumBindless() const
	{
		return m_numBindless;
	}

	uint32 ShaderResourceStatistics::TotalBinding() const
	{
		return NumSRV() + NumUAV() + NumCB() + NumSampler();
	}

	uint32 ShaderResourceStatistics::NumResourceCategory() const
	{
		uint32 numResourceCategory = 0;
		if ( NumSRV() > 0 )
		{
			++numResourceCategory;
		}
		if ( NumUAV() > 0 )
		{
			++numResourceCategory;
		}
		if ( NumCB() > 0 )
		{
			++numResourceCategory;
		}
		if ( NumSampler() > 0 )
		{
			++numResourceCategory;
		}

		return numResourceCategory;
	}

	ShaderResourceStatistics::ShaderResourceStatistics( uint32 numSRV, uint32 numUAV, uint32 numCB, uint32 numSampler, uint32 hasBindless ) noexcept
		: m_numSRV( numSRV )
		, m_numUAV( numUAV )
		, m_numCB( numCB )
		, m_numSampler( numSampler )
		, m_numBindless( hasBindless ) {}

	ShaderResourceStatistics& ShaderResourceStatistics::operator+=( const ShaderResourceStatistics& other )
	{
		m_numSRV += other.m_numSRV;
		m_numUAV += other.m_numUAV;
		m_numCB += other.m_numCB;
		m_numSampler += other.m_numSampler;
		m_numBindless += other.m_numBindless;

		return *this;
	}

	ShaderResourceStatistics ShaderResourceStatistics::SurveyShader( const Shader& shader )
	{
		const ShaderParameterInfo& paramInfo = shader.GetParameterInfo();
		return SurveyShaderParamInfo( paramInfo );
	}

	void Shader::UpdateByteCodeAndParameterInfo( const void* byteCode, size_t byteCodeSize, const ShaderParameterInfo& paramInfo )
	{
		m_byteCodeSize = byteCodeSize;

		delete[] m_byteCode;
		m_byteCode = new uint8[m_byteCodeSize];
		std::memcpy( m_byteCode, byteCode, m_byteCodeSize );

		m_parameterInfo = &paramInfo;
	}

	RefHandle<VertexShader> VertexShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<VertexShader> newShader = GetInterface<IResourceManager>( )->CreateVertexShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<GeometryShader> GeometryShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<GeometryShader> newShader = GetInterface<IResourceManager>( )->CreateGeometryShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<PixelShader> PixelShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<PixelShader> newShader = GetInterface<IResourceManager>( )->CreatePixelShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<ComputeShader> ComputeShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<ComputeShader> newShader = GetInterface<IResourceManager>( )->CreateComputeShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<MeshShader> MeshShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<MeshShader> newShader = GetInterface<IResourceManager>()->CreateMeshShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<AmplificationShader> AmplificationShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<AmplificationShader> newShader = GetInterface<IResourceManager>()->CreateAmplificationShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<RayGenerationShader> RayGenerationShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<RayGenerationShader> newShader = GetInterface<IResourceManager>()->CreateRayGenerationShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<IntersectionShader> IntersectionShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<IntersectionShader> newShader = GetInterface<IResourceManager>()->CreateIntersectionShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<AnyHitShader> AnyHitShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<AnyHitShader> newShader = GetInterface<IResourceManager>()->CreateAnyHitShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<ClosestHitShader> ClosestHitShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<ClosestHitShader> newShader = GetInterface<IResourceManager>()->CreateClosestHitShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<MissShader> MissShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<MissShader> newShader = GetInterface<IResourceManager>()->CreateMissShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}

	RefHandle<CallableShader> CallableShader::Create( const void* byteCode, size_t byteCodeSize, const std::string& entryPoint, const ShaderParameterInfo& paramInfo )
	{
		RefHandle<CallableShader> newShader = GetInterface<IResourceManager>()->CreateCallableShader( byteCode, byteCodeSize, entryPoint, paramInfo );
		EnqueueRenderTask(
			[shader = newShader]
			{
				shader->Init();
			});

		return newShader;
	}
}
