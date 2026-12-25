#include "VertexCollection.h"

#include "ArchiveUtility.h"
#include "MeshDescription.h"
#include "VertexBufferBundle.h"

namespace rendercore
{
	Name ConvertToShaderParameterName( const VertexStream& stream )
	{
		static Name PositionName( "POSITION" );
		static Name NormalName( "NORMAL" );
		static Name TexcoordName( "TEXCOORD" );

		const Name& streamName = stream.GetName();

		if ( streamName == PositionName )
		{
			return StaticName( "Positions" );
		}
		else if ( streamName == NormalName )
		{
			return StaticName( "Normals" );
		}
		else if ( streamName.Str().starts_with( TexcoordName.Str() ) )
		{
			std::string_view indexString = streamName.Str().substr( TexcoordName.Str().length() );
			return Name( std::string( "Texcoords" ) + std::string( indexString ) );
		}

		return StaticName("None");
	}

	VertexStream::VertexStream( const char* name, agl::ResourceFormat format, uint32 count, bool isDynamic )
		: m_name( name )
		, m_format( format )
		, m_count( count )
		, m_isDynamic( isDynamic )
	{
		m_stride = ( agl::BitPerPixel( format ) + 7 ) / 8;

		if ( m_isDynamic == false )
		{
			m_data.resize( m_stride * m_count );
		}
	}

	Archive& operator<<( Archive& ar, VertexStream& stream )
	{
		ar << stream.m_name
			<< stream.m_format
			<< stream.m_stride
			<< stream.m_count
			<< stream.m_isDynamic
			<< stream.m_data;

		return ar;
	}

	void VertexStreamLayout::AddLayout( const char* name, uint32 index, agl::ResourceFormat format, uint32 slot, uint32 stride, bool isInstanceData, uint32 instanceDataStep, int32 streamIndex )
	{
		m_streamIndices[Size()] = streamIndex;
		VertexLayoutDesc::AddLayout( name, index, format, slot, stride, isInstanceData, instanceDataStep );
	}

	Archive& operator<<( Archive& ar, VertexStreamLayout& layout )
	{
		ar << static_cast<VertexLayoutDesc&>( layout );

		for ( uint32 i = 0; i < layout.Size(); ++i )
		{
			ar << layout.m_streamIndices[i];
		}

		return ar;
	}

	void VertexCollection::InitResource()
	{
		m_vbs.resize( m_streams.size() );

		uint32 i = 0;
		for ( const auto& stream : m_streams )
		{
			m_vbs[i++] = VertexBuffer( stream.Stride(), stream.Count(), stream.GetFormat(), agl::ResourceState::Common, stream.IsDynamic() ? nullptr : stream.Data(), stream.IsDynamic() );
			m_hasTexcoord = stream.GetName() == StaticName( "TEXCOORD" );
		}
	}

	uint32 VertexCollection::AddStream( const VertexStream& stream )
	{
		m_streams.emplace_back( stream );
		return static_cast<uint32>( m_streams.size() );
	}

	uint32 VertexCollection::AddStream( VertexStream&& stream )
	{
		m_streams.emplace_back( std::move( stream ) );
		return static_cast<uint32>( m_streams.size() );
	}

	VertexBuffer* VertexCollection::GetVertexBuffer( const Name& name )
	{
		auto streamIndex = FindStreamIndex( name );
		if ( streamIndex )
		{
			return &m_vbs[streamIndex.value()];
		}

		return nullptr;
	}

	void VertexCollection::InitLayout( const agl::VertexLayoutData* layoutData, uint32 count, VertexStreamLayoutType layoutType )
	{
		if ( layoutType == VertexStreamLayoutType::PositionOnly )
		{
			m_positionLayout = SetupVertexLayout( layoutData, count );
		}
		else if ( layoutType == VertexStreamLayoutType::PositionNormal )
		{
			m_positionNormalLayout = SetupVertexLayout( layoutData, count );
		}
		else
		{
			m_defaultLayout = SetupVertexLayout( layoutData, count );
		}
	}

	const VertexStreamLayout& VertexCollection::VertexLayout( VertexStreamLayoutType layoutType ) const
	{
		if ( layoutType == VertexStreamLayoutType::PositionOnly )
		{
			return m_positionLayout;
		}
		else if ( layoutType == VertexStreamLayoutType::PositionNormal )
		{
			return m_positionNormalLayout;
		}

		return m_defaultLayout;
	}

	void VertexCollection::Bind( VertexBufferBundle& bundle, VertexStreamLayoutType layoutType ) const
	{
		const VertexStreamLayout* layout;
		if ( layoutType == VertexStreamLayoutType::PositionOnly )
		{
			layout = &m_positionLayout;
		}
		else if ( layoutType == VertexStreamLayoutType::PositionNormal )
		{
			layout = &m_positionNormalLayout;
		}
		else
		{
			layout = &m_defaultLayout;
		}

		for ( uint32 i = 0; i < layout->Size(); ++i )
		{
			int32 streamIndex = layout->StreamIndex( i );
			uint32 slot = layout->GetData()[i].m_slot;

			if ( streamIndex != -1 )
			{
				bundle.Bind( m_vbs[streamIndex], slot );
			}
		}
	}

	void VertexCollection::Bind( const agl::ShaderParameterMap& shaderParameterMap, agl::SingleShaderBindings& singleShaderBinding )
	{
		for ( uint32 i = 0; i < m_streams.size(); ++i )
		{
			if ( m_vbs[i].Resource() == nullptr )
			{
				continue;
			}

			agl::ShaderParameter parameter = shaderParameterMap.GetParameter( ConvertToShaderParameterName( m_streams[i] ) );
			singleShaderBinding.AddSRV( parameter, m_vbs[i].Resource()->SRV() );
		}
	}

	bool VertexCollection::HasTexCoord() const
	{
		return m_hasTexcoord;
	}

	Archive& operator<<( Archive& ar, VertexCollection& collection )
	{
		ar << collection.m_streams
			<< collection.m_positionLayout
			<< collection.m_positionNormalLayout
			<< collection.m_defaultLayout;

		return ar;
	}

	std::optional<uint32> VertexCollection::FindStreamIndex( const Name& name ) const
	{
		for ( uint32 i = 0; i < m_streams.size(); ++i )
		{
			if ( m_streams[i].GetName() == name )
			{
				return i;
			}
		}

		return { };
	}

	VertexStreamLayout VertexCollection::SetupVertexLayout( const agl::VertexLayoutData* layoutData, uint32 count )
	{
		VertexStreamLayout layout;

		for ( uint32 i = 0; i < count; ++i )
		{
			const agl::VertexLayoutData& elem = layoutData[i];
			auto streamIndex = FindStreamIndex( elem.m_name );
			if ( streamIndex )
			{
				layout.AddLayout( elem.m_name.Str().data(),
					elem.m_index,
					elem.m_format,
					elem.m_slot,
					elem.m_stride,
					elem.m_isInstanceData,
					elem.m_instanceDataStep,
					*streamIndex );
			}
		}

		return layout;
	}

	VertexCollection BuildFromMeshDescription( const MeshDescription& desc )
	{
		VertexCollection collection;

		const std::vector<Vector>& pos = desc.m_positions;
		const std::vector<Vector>& normal = desc.m_normals;
		const std::vector<Vector2>& texCoord = desc.m_texCoords;
		const std::vector<MeshVertexInstance>& vertexInstances = desc.m_vertexInstances;
		uint32 vertexInstanceCount = static_cast<uint32>( vertexInstances.size() );

		agl::VertexLayoutData layoutData[agl::MaxVertexLayouts] = {};
		uint32 numLayoutData = 0;
		uint32 slot = 0;

		// Only Position
		{
			VertexStream posStream( "POSITION", agl::ResourceFormat::R32G32B32_FLOAT, vertexInstanceCount );

			auto data = reinterpret_cast<Vector*>( posStream.Data() );
			for ( size_t i = 0; i < vertexInstances.size(); ++i )
			{
				const MeshVertexInstance& instance = vertexInstances[i];
				data[i] = pos[instance.m_positionId];
			}

			collection.AddStream( std::move( posStream ) );

			layoutData[numLayoutData++] = {
				.m_isInstanceData = false,
				.m_index = 0,
				.m_format = agl::ResourceFormat::R32G32B32_FLOAT,
				.m_slot = slot++,
				.m_stride = sizeof( Vector ),
				.m_instanceDataStep = 0,
				.m_name = StaticName( "POSITION" )
			};

			collection.InitLayout( layoutData, numLayoutData, VertexStreamLayoutType::PositionOnly );
		}

		// Normal
		{
			if ( normal.size() > 0 )
			{
				VertexStream normalStream( "NORMAL", agl::ResourceFormat::R32G32B32_FLOAT, vertexInstanceCount );

				auto data = reinterpret_cast<Vector*>( normalStream.Data() );
				for ( size_t i = 0; i < vertexInstances.size(); ++i )
				{
					const MeshVertexInstance& instance = vertexInstances[i];
					data[i] = normal[instance.m_normalId];
				}

				collection.AddStream( std::move( normalStream ) );

				layoutData[numLayoutData++] = {
					.m_isInstanceData = false,
					.m_index = 0,
					.m_format = agl::ResourceFormat::R32G32B32_FLOAT,
					.m_slot = slot++,
					.m_stride = sizeof( Vector ),
					.m_instanceDataStep = 0,
					.m_name = StaticName( "NORMAL" )
				};

				collection.InitLayout( layoutData, numLayoutData, VertexStreamLayoutType::PositionNormal );
			}
		}

		// Default
		{
			if ( texCoord.size() > 0 )
			{
				VertexStream texCoordStream( "TEXCOORD", agl::ResourceFormat::R32G32_FLOAT, vertexInstanceCount );

				auto data = reinterpret_cast<Vector2*>( texCoordStream.Data() );
				for ( size_t i = 0; i < vertexInstances.size(); ++i )
				{
					const MeshVertexInstance& instance = vertexInstances[i];
					data[i] = texCoord[instance.m_texCoordId];
				}

				collection.AddStream( std::move( texCoordStream ) );

				layoutData[numLayoutData++] = {
					.m_isInstanceData = false,
					.m_index = 0,
					.m_format = agl::ResourceFormat::R32G32_FLOAT,
					.m_slot = slot++,
					.m_stride = sizeof( Vector2 ),
					.m_instanceDataStep = 0,
					.m_name = StaticName( "TEXCOORD" )
				};
			}

			collection.InitLayout( layoutData, numLayoutData, VertexStreamLayoutType::Default );
		}

		return collection;
	}
}
