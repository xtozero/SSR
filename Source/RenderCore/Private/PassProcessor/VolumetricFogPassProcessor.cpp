#include "VolumetricFogPassProcessor.h"

#include "CommonRenderResource.h"
#include "GlobalShaders.h"
#include "RenderOption.h"
#include "VertexCollection.h"

namespace rendercore
{
	class TricubicTextureSamplingDim : DEFINE_BOOL_DIMENSION( "TricubicTextureSampling" );

	class DrawVolumetricFogPS final : public GlobalShaderBase<PixelShader, DrawVolumetricFogPS>
	{
		using GlobalShaderBase::GlobalShaderBase;

	public:
		using PermutationType = ShaderPermutation<TricubicTextureSamplingDim>;
	};

	REGISTER_GLOBAL_SHADER( DrawVolumetricFogPS, "VolumetricFog/PS_DrawVolumetricFog.fx", "main" );

	std::optional<DrawSnapshot> VolumetricFogDrawPassProcessor::ProcessInternal( const PrimitiveSubMesh& subMesh, const PassShader& passShader )
	{
		BlendOption volumetricFogDrawPassBlendOption;
		RenderTargetBlendOption& rt0BlendOption = volumetricFogDrawPassBlendOption.m_renderTarget[0];
		rt0BlendOption.m_blendEnable = true;
		rt0BlendOption.m_srcBlend = agl::Blend::One;
		rt0BlendOption.m_destBlend = agl::Blend::SrcAlpha;
		rt0BlendOption.m_srcBlendAlpha = agl::Blend::Zero;
		rt0BlendOption.m_destBlendAlpha = agl::Blend::One;

		DepthStencilOption depthStencilOption;
		depthStencilOption.m_depth.m_enable = false;
		depthStencilOption.m_depth.m_writeDepth = false;

		PassRenderOption passRenderOption = {
			.m_blendOption = &volumetricFogDrawPassBlendOption,
			.m_depthStencilOption = &depthStencilOption
		};

		return BuildDrawSnapshot( subMesh, passShader, passRenderOption, VertexStreamLayoutType::Default );
	}

	PassShader VolumetricFogDrawPassProcessor::CollectPassShader( [[maybe_unused]] const VertexCollection& vertexCollection, [[maybe_unused]] MaterialResource& material ) const
	{
		DrawVolumetricFogPS::PermutationType permutation;
		permutation.SetValue<TricubicTextureSamplingDim>( 1 );

		PassShader passShader = {
			.m_vertexShader = FullScreenQuadVS(),
			.m_pixelShader = DrawVolumetricFogPS( permutation )
		};

		return passShader;
	}
}
