#pragma once

#include "GraphicsApiResource.h"
#include "NameTypes.h"
#include "SizedTypes.h"
#include "VertexBuffer.h"
#include "VertexLayout.h"

#include <optional>
#include <vector>

class Archive;

namespace agl
{
	class ShaderParameterMap;
	class SingleShaderBindings;
}

namespace rendercore
{
	class VertexBufferBundle;
	struct MeshDescription;

	class VertexStream final
	{
	public:
		uint8* Data()
		{
			return m_data.data();
		}

		const uint8* Data() const
		{
			return m_data.data();
		}

		const Name& GetName() const
		{
			return m_name;
		}

		agl::ResourceFormat GetFormat() const
		{
			return m_format;
		}

		uint32 Stride() const
		{
			return m_stride;
		}

		uint32 Count() const
		{
			return m_count;
		}

		bool IsDynamic() const
		{
			return m_isDynamic;
		}

		VertexStream( const char* name, agl::ResourceFormat format, uint32 count, bool isDynamic = false );
		VertexStream() = default;

		friend Archive& operator<<( Archive& ar, VertexStream& stream );

	private:
		Name m_name;
		agl::ResourceFormat m_format = agl::ResourceFormat::Unknown;
		uint32 m_stride = 0;
		uint32 m_count = 0;
		bool m_isDynamic = false;

		std::vector<uint8> m_data;
	};

	class VertexStreamLayout final : public VertexLayoutDesc
	{
	public:
		void AddLayout( const char* name, uint32 index, agl::ResourceFormat format, uint32 slot, uint32 stride, bool isInstanceData, uint32 instanceDataStep, int32 streamIndex );

		int32 StreamIndex( uint32 index ) const
		{
			return m_streamIndices[index];
		}

		friend Archive& operator<<( Archive& ar, VertexStreamLayout& layout );

	private:
		int32 m_streamIndices[agl::MaxVertexLayouts] = {};
	};

	enum class VertexStreamLayoutType : uint8
	{
		Default = 0,
		PositionNormal,
		PositionOnly,
	};

	class VertexCollection final
	{
	public:
		void InitResource();

		uint32 AddStream( const VertexStream& stream );
		uint32 AddStream( VertexStream&& stream );

		[[nodiscard]] VertexBuffer* GetVertexBuffer( const Name& name );

		void InitLayout( const agl::VertexLayoutData* layoutData, uint32 count, VertexStreamLayoutType layoutType );

		const VertexStreamLayout& VertexLayout( VertexStreamLayoutType layoutType ) const;

		void Bind( VertexBufferBundle& bundle, VertexStreamLayoutType layoutType ) const;
		void Bind( const agl::ShaderParameterMap& shaderParameterMap, agl::SingleShaderBindings& singleShaderBinding );

		bool HasTexCoord() const;

		friend Archive& operator<<( Archive& ar, VertexCollection& collection );

	private:
		std::optional<uint32> FindStreamIndex( const Name& name ) const;
		VertexStreamLayout SetupVertexLayout( const agl::VertexLayoutData* layoutData, uint32 count );

		std::vector<VertexStream> m_streams;
		mutable std::vector<VertexBuffer> m_vbs;

		VertexStreamLayout m_positionLayout;
		VertexStreamLayout m_positionNormalLayout;
		VertexStreamLayout m_defaultLayout;

		bool m_hasTexcoord = false;
	};

	VertexCollection BuildFromMeshDescription( const MeshDescription& desc );
}
