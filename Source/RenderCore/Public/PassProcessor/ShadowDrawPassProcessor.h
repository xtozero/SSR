#pragma once

#include "PassProcessor.h"

namespace rendercore
{
	class CascadeShadowDrawPassProcessor final : public IPassProcessor
	{
	protected:
		virtual std::optional<DrawSnapshot> ProcessInternal( const PrimitiveSubMesh& subMesh, const PassShader& passShader ) override;
		virtual PassShader CollectPassShader( const VertexCollection& vertexCollection, MaterialResource& material ) const override;
	};

	class PointShadowDrawPassProcessor final : public IPassProcessor
	{
	protected:
		virtual std::optional<DrawSnapshot> ProcessInternal( const PrimitiveSubMesh& subMesh, const PassShader& passShader ) override;
		virtual PassShader CollectPassShader( const VertexCollection& vertexCollection, MaterialResource& material ) const override;
	};
}
