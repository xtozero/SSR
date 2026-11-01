#include "Proxies/StaticMeshPrimitiveProxy.h"

#include "AbstractGraphicsInterface.h"
#include "Components/StaticMeshComponent.h"
#include "DrawSnapshot.h"
#include "Material/MaterialResource.h"
#include "Mesh/StaticMesh.h"
#include "Mesh/StaticMeshResource.h"
#include "RenderOption.h"
#include "Scene/PrimitiveSceneInfo.h"
#include "Scene/SceneConstantBuffers.h"
#include "TaskScheduler.h"

namespace rendercore
{
	StaticMeshPrimitiveProxy::StaticMeshPrimitiveProxy( const logic::StaticMeshComponent& component ) 
		: m_pStaticMesh( component.GetStaticMesh() )
		, m_pRenderData( m_pStaticMesh->RenderData() )
		, m_pRenderOption( component.GetRenderOption() )
		, m_materials( component.NumMaterials() )
	{
		for ( uint32 i = 0; i < component.NumMaterials(); ++i )
		{
			m_materials[i] = component.GetMaterial( i );
		}
	}

	void StaticMeshPrimitiveProxy::CreateRenderData()
	{
		assert( IsInRenderThread() );
		m_pRenderData->CreateRenderResource();
	}

	void StaticMeshPrimitiveProxy::PrepareSubMeshs()
	{
		assert( IsInRenderThread() );
		uint32 lodSize = m_pRenderData->LODSize();

		for ( uint32 lod = 0; lod < lodSize; ++lod )
		{
			StaticMeshLODResource& lodResource = m_pRenderData->LODResource( lod );

			uint32 sectionSize = static_cast<uint32>( lodResource.m_sections.size() );
			for ( uint32 sectionIndex = 0; sectionIndex < sectionSize; ++sectionIndex )
			{
				if ( auto meshDrawInfo = GatherMeshDrawInfo( lod, sectionIndex ) )
				{
					PrimitiveSubMesh& subMesh = m_primitiveSceneInfo->AddSubMesh();
					std::construct_at( &subMesh, *meshDrawInfo );
				}
			}
		}
	}

	void StaticMeshPrimitiveProxy::TakeSnapshot( RenderFrameArray<DrawSnapshot>& outSnapshotStorage, RenderFrameArray<VisibleDrawSnapshot>& outVisibleSnapshot ) const
	{
		// To Do : will make lod available later
		StaticMeshLODResource& lodResource = m_pRenderData->LODResource( 0 );
		uint32 sectionSize = static_cast<uint32>( lodResource.m_sections.size() );

		for ( uint32 sectionIndex = 0; sectionIndex < sectionSize; ++sectionIndex )
		{
			std::optional<DrawSnapshot> snapshot = TakeSnapshot( 0, sectionIndex );

			if ( snapshot )
			{
				outSnapshotStorage.emplace_back( std::move( snapshot.value() ) );
				VisibleDrawSnapshot& visibleSnapshot = outVisibleSnapshot.emplace_back();
				visibleSnapshot.m_primitiveId = PrimitiveId();
				visibleSnapshot.m_numInstance = 1;
				visibleSnapshot.m_snapshotBucketId = -1;
				visibleSnapshot.m_drawSnapshot = &outSnapshotStorage.back();
			}
		}
	}

	std::optional<DrawSnapshot> StaticMeshPrimitiveProxy::TakeSnapshot( uint32 lod, uint32 sectionIndex ) const
	{
		assert( IsInRenderThread() );
		uint32 lodSize = m_pRenderData->LODSize();
		if ( lod >= lodSize )
		{
			return {};
		}

		auto& graphicsInterface = GraphicsInterface();

		StaticMeshLODResource& lodResource = m_pRenderData->LODResource( lod );
		const VertexCollection& vertexCollection = lodResource.m_vertexCollection;
		VertexStreamLayout vertexlayout = vertexCollection.VertexLayout( VertexStreamLayoutType::Default );

		uint32 primitiveIdSlot = vertexlayout.Size();
		vertexlayout.AddLayout( "PRIMITIVEID", 0,
			agl::ResourceFormat::R32_UINT,
			primitiveIdSlot,
			sizeof( uint32 ),
			true,
			1,
			-1 );

		DrawSnapshot snapshot;
		vertexCollection.Bind( snapshot.m_vertexStream, VertexStreamLayoutType::Default );
		snapshot.m_primitiveIdSlot = primitiveIdSlot;
		snapshot.m_indexBuffer = lodResource.m_ib;

		GraphicsPipelineState& pipelineState = snapshot.m_pipelineState;
		const StaticMeshSection& section = lodResource.m_sections[sectionIndex];
		auto materialResource = m_materials[section.m_materialIndex]->GetMaterialResource();
		if ( materialResource )
		{
			pipelineState.m_shaderState.m_vertexShader = materialResource->GetVertexShader();
			pipelineState.m_shaderState.m_geometryShader = materialResource->GetGeometryShader();
			pipelineState.m_shaderState.m_pixelShader = materialResource->GetPixelShader();

			auto initializer = CreateShaderBindingsInitializer( pipelineState.m_shaderState );
			snapshot.m_shaderBindings.Initialize( initializer );

			materialResource->TakeSnapshot( snapshot );
		}

		if ( m_pRenderOption->m_blendOption )
		{
			pipelineState.m_blendState = graphicsInterface.FindOrCreate( *m_pRenderOption->m_blendOption );
		}

		if ( m_pRenderOption->m_depthStencilOption )
		{
			pipelineState.m_depthStencilState = graphicsInterface.FindOrCreate( *m_pRenderOption->m_depthStencilOption );
		}

		if ( m_pRenderOption->m_rasterizerOption )
		{
			pipelineState.m_rasterizerState = graphicsInterface.FindOrCreate( *m_pRenderOption->m_rasterizerOption );
		}

		pipelineState.m_primitive = agl::ResourcePrimitive::Trianglelist;

		snapshot.m_count = section.m_count;
		snapshot.m_startIndexLocation = section.m_startLocation;
		snapshot.m_baseVertexLocation = 0;

		if ( pipelineState.m_shaderState.m_vertexShader )
		{
			pipelineState.m_shaderState.m_vertexLayout = graphicsInterface.FindOrCreate( *pipelineState.m_shaderState.m_vertexShader, vertexlayout );
		}

		PreparePipelineStateObject( snapshot );

		return snapshot;
	}

	std::optional<MeshDrawInfo> StaticMeshPrimitiveProxy::GatherMeshDrawInfo( uint32 lod, uint32 sectionIndex ) const
	{
		uint32 lodSize = m_pRenderData->LODSize();
		if ( lod >= lodSize )
		{
			return {};
		}

		StaticMeshLODResource& lodResource = m_pRenderData->LODResource( lod );
		if ( sectionIndex >= lodResource.m_sections.size() )
		{
			return {};
		}

		StaticMeshSection& section = lodResource.m_sections[sectionIndex];

		MeshDrawInfo info;

		info.m_vertexCollection = &lodResource.m_vertexCollection;
		info.m_indexBuffer = &lodResource.m_ib;

		info.m_meshlet = &section.m_meshletBuffer;
		info.m_meshletVertices = &lodResource.m_meshletVertexBuffer;
		info.m_meshletTriangles = &lodResource.m_meshletTriangleBuffer;

		info.m_material = m_materials[section.m_materialIndex]->GetMaterialResource();
		info.m_renderOption = &*m_pRenderOption;

		info.m_startLocation = section.m_startLocation;
		info.m_count = section.m_count;
		info.m_numMeshlets = static_cast<uint32>( section.m_meshlets.size() );

		info.m_lod = lod;
		info.m_sectionIndex = sectionIndex;

		return info;
	}

	void StaticMeshPrimitiveProxy::AddToRaytracingScene( RaytracingScene& raytracingScene )
	{
		PrimitiveProxy::AddToRaytracingScene( raytracingScene );

		if ( m_primitiveSceneInfo == nullptr )
		{
			return;
		}

		raytracingScene.AddInstance( *m_primitiveSceneInfo, m_pRenderData->GetBLAS() );
	}
}
