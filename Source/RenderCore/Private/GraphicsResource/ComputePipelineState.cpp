#include "ComputePipelineState.h"

#include "Shader.h"

namespace rendercore
{
	RefHandle<agl::ComputePipelineState> PrepareComputePipelineState( ComputeShader* computeShader )
	{
		agl::ComputePipelineStateDesc desc = {
			.m_computeShader = computeShader->Resource(),
		};

		return agl::ComputePipelineState::Create( desc );
	}
}