#include "RaytracingPipelineState.h"

namespace agl
{
    size_t RaytracingPipelineStateDesc::GetHash() const
    {
        static size_t typeHash = typeid( RaytracingPipelineStateDesc ).hash_code();
        size_t hash = typeHash;

        HashCombine( hash, m_shaderTableDesc.GetHash() );
        HashCombine( hash, m_maxPayloadSizeInBytes );
        HashCombine( hash, m_maxAttributeSizeInBytes );
        HashCombine( hash, m_maxTraceRecursionDepth );

        return hash;
    }

    RefHandle<RaytracingPipelineState> RaytracingPipelineState::Create( const RaytracingPipelineStateDesc& desc )
    {
        return GetInterface<IResourceManager>()->CreateRaytracingPipelineState( desc );
    }

    ShaderBindings CreateShaderBindings( const RaytracingPipelineState* pipelineState )
    {
        ShaderBindings shaderBindings;
        shaderBindings.Initialize( pipelineState->GetShaderBindingsInitializer() );

        return shaderBindings;
    }
}
