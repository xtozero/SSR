#include "D3D11CommandList.h"

#include "D3D11Api.h"
#include "D3D11Buffer.h"
#include "D3D11PipelineState.h"
#include "D3D11ResourceViews.h"
#include "D3D11SamplerState.h"
#include "D3D11Texture.h"
#include "DirectXTex.h"

#include "ShaderBindings.h"

#include <cassert>
#include <d3d11.h>

namespace
{
	using ::agl::Buffer;
	using ::agl::BufferDesc;
	using ::agl::D3D11Buffer;
	using ::agl::ResourceAccess;
	using ::agl::ResourceBindType;
	using ::agl::ResourceMisc;
	using ::agl::Texture;
	using ::agl::TextureBase;
	using ::agl::TextureDesc;

	void UpdateSubresource( ID3D11DeviceContext& context, Buffer* dest, const void* src, uint32 destOffset, uint32 numByte )
	{
		auto destBuffer = static_cast<D3D11Buffer*>( dest );
		if ( destBuffer == nullptr )
		{
			return;
		}

		const BufferDesc& destDesc = destBuffer->GetDesc();
		if ( numByte == 0 )
		{
			numByte = destDesc.m_stride * destDesc.m_count;
		}

		BufferDesc intermediateDesc = {
			.m_stride = numByte,
			.m_count = 1,
			.m_access = ResourceAccess::Upload,
			.m_bindType = ResourceBindType::CopySource,
			.m_miscFlag = ResourceMisc::Intermediate,
			.m_format = destDesc.m_format
		};

		auto intermediate = RefStaticCast<D3D11Buffer>( Buffer::Create( intermediateDesc, "UpdateSubresource.Intermediate" ) );

		D3D11_MAPPED_SUBRESOURCE lockedResource = {};
		[[maybe_unused]] HRESULT hr = context.Map( intermediate->Resource(), 0, D3D11_MAP_WRITE_DISCARD, 0, &lockedResource );
		assert( SUCCEEDED( hr ) );

		std::memcpy( lockedResource.pData, src, numByte );

		context.Unmap( intermediate->Resource(), 0 );

		D3D11_BOX srcRange = {
			.left = 0,
			.top = 0,
			.front = 0,
			.right = numByte,
			.bottom = 1,
			.back = 1
		};

		context.CopySubresourceRegion(
			destBuffer->Resource(),
			0,
			destOffset,
			0,
			0,
			intermediate->Resource(),
			0,
			&srcRange
		);
	}

	void UpdateSubresource( ID3D11DeviceContext& context, Texture* dest, const void* src, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource )
	{
		auto destTexture = static_cast<TextureBase*>( dest );
		if ( destTexture == nullptr )
		{
			return;
		}

		const TextureDesc& destDesc = destTexture->GetDesc();
		bool bIsTexture3D = HasAnyFlags( destDesc.m_miscFlag, ResourceMisc::Texture3D );

		CubeArea<uint32> destArea;
		if ( pDestArea == nullptr )
		{
			destArea = {
				.m_left = 0,
				.m_top = 0,
				.m_front = 0,
				.m_right = destDesc.m_width,
				.m_bottom = destDesc.m_height,
				.m_back = bIsTexture3D ? destDesc.m_depth : 1,
			};
		}
		else
		{
			destArea = *pDestArea;
		}

		TextureDesc intermediateDesc = {
			.m_width = destArea.m_right - destArea.m_left,
			.m_height = destArea.m_bottom - destArea.m_top,
			.m_depth = bIsTexture3D ? ( destArea.m_back - destArea.m_front ) : 1,
			.m_sampleCount = destDesc.m_sampleCount,
			.m_sampleQuality = destDesc.m_sampleQuality,
			.m_mipLevels = 1,
			.m_format = destDesc.m_format,
			.m_access = ResourceAccess::Upload,
			.m_bindType = ResourceBindType::CopySource,
			.m_miscFlag = bIsTexture3D ? ( ResourceMisc::Texture3D | ResourceMisc::Intermediate ) : ResourceMisc::Intermediate
		};

		auto intermediate = RefStaticCast<TextureBase>( Texture::Create( intermediateDesc, "UpdateSubresource.Intermediate" ) );

		D3D11_MAPPED_SUBRESOURCE lockedResource = {};
		[[maybe_unused]] HRESULT hr = context.Map( static_cast<ID3D11Resource*>( intermediate->Resource() ), 0, D3D11_MAP_WRITE_DISCARD, 0, &lockedResource );
		assert( SUCCEEDED( hr ) );

		auto srcData = static_cast<const uint8*>( src );
		auto destData = static_cast<uint8*>( lockedResource.pData );

		for ( uint32 z = 0; z < destDesc.m_depth; ++z )
		{
			uint8* row = destData;

			for ( uint32 y = 0; y < destDesc.m_height; ++y )
			{
				std::memcpy( row, srcData, srcRowSize );
				srcData += srcRowSize;
				row += lockedResource.RowPitch;
			}

			destData += lockedResource.DepthPitch;
		}

		context.Unmap( static_cast<ID3D11Resource*>( intermediate->Resource() ), 0 );

		D3D11_BOX srcRange = {
			.left = 0,
			.top = 0,
			.front = 0,
			.right = intermediateDesc.m_width,
			.bottom = intermediateDesc.m_height,
			.back = intermediateDesc.m_depth
		};

		context.CopySubresourceRegion(
			static_cast<ID3D11Resource*>( destTexture->Resource() ),
			subresource,
			destArea.m_left,
			destArea.m_top,
			destArea.m_front,
			static_cast<ID3D11Resource*>( intermediate->Resource() ),
			0,
			&srcRange
		);
	}
}

namespace agl
{
	void D3D11CommandList::Prepare()
	{
		m_globalConstantBuffers.Prepare();

		for ( auto commandList : m_parallelCommandLists )
		{
			auto d3d12CommandList = static_cast<D3D11ParallelCommandList*>( commandList );
			d3d12CommandList->Prepare();
		}

		m_numUsedParallelCommandList = 0;
	}

	void D3D11CommandList::AddTransition( [[maybe_unused]] const ResourceTransition& transition )
	{
		// Do Nothing
	}

	void D3D11CommandList::AddUavBarrier( [[maybe_unused]] const UavBarrier& uavBarrier )
	{
		// Do Nothing
	}

	void D3D11CommandList::BeginQuery( void* rawQuery )
	{
		auto d3d11Query = static_cast<ID3D11Query*>( rawQuery );
		D3D11Context().Begin( d3d11Query );
	}

	void D3D11CommandList::EndQuery( void* rawQuery )
	{
		auto d3d11Query = static_cast<ID3D11Query*>( rawQuery );
		D3D11Context().End( d3d11Query );
	}

	void D3D11CommandList::BeginEvent( const char* eventName )
	{
		assert( m_annotation.Get() != nullptr );

		constexpr uint32 MaxLen = 256;
		static wchar_t EventName[MaxLen] = {};

		ToWideChar( EventName, MaxLen, eventName );
		m_annotation->BeginEvent( EventName );
	}

	void D3D11CommandList::EndEvent()
	{
		assert( m_annotation.Get() != nullptr );

		m_annotation->EndEvent();
	}

	void D3D11CommandList::Commit()
	{
		for ( size_t i = 0; i < m_parallelCommandLists.size(); ++i )
		{
			auto d3d12CommandList = static_cast<D3D11ParallelCommandList*>( m_parallelCommandLists[i] );
			d3d12CommandList->Close();

			d3d12CommandList->Commit();
		}
	}

	void D3D11CommandList::CopyResource( Texture* dest, Texture* src, [[maybe_unused]] bool bAsync )
	{
		if ( dest == nullptr || src == nullptr )
		{
			assert( "Can't copy with null resource" );
			return;
		}

		ID3D11Resource* destResource = nullptr;
		ID3D11Resource* srcResource = nullptr;

		if ( auto destTexture = static_cast<TextureBase*>( dest ) )
		{
			destResource = static_cast<ID3D11Resource*>( destTexture->Resource() );
		}

		if ( auto srcTexture = static_cast<TextureBase*>( src ) )
		{
			srcResource = static_cast<ID3D11Resource*>( srcTexture->Resource() );
		}

		D3D11Context().CopyResource( destResource, srcResource );
	}

	void D3D11CommandList::CopyResource( Buffer* dest, Buffer* src, [[maybe_unused]] bool bAsync, uint32 numByte )
	{
		if ( dest == nullptr || src == nullptr )
		{
			assert( "Can't copy with null resource" );
			return;
		}

		ID3D11Resource* destResource = nullptr;
		ID3D11Resource* srcResource = nullptr;

		if ( auto destBuffer = static_cast<D3D11Buffer*>( dest ) )
		{
			destResource = destBuffer->Resource();
		}

		if ( auto srcBuffer = static_cast<D3D11Buffer*>( src ) )
		{
			srcResource = srcBuffer->Resource();
		}

		const BufferDesc& destDesc = dest->GetDesc();
		const BufferDesc& srcDesc = src->GetDesc();

		if ( ( numByte == 0 )
			|| ( ( destDesc.m_stride * destDesc.m_count ) == ( srcDesc.m_stride * srcDesc.m_count ) ) )
		{
			D3D11Context().CopyResource( destResource, srcResource );
		}
		else
		{
			D3D11_BOX srcBox = {
				.left = 0,
				.top = 0,
				.front = 0,
				.right = numByte,
				.bottom = 1,
				.back = 1,
			};

			D3D11Context().CopySubresourceRegion(destResource, 0, 0, 0, 0, srcResource, 0, &srcBox );
		}
	}

	void D3D11CommandList::UpdateSubresource( Texture* dest, const std::span<const uint8>& src, uint32 srcRowSize, [[maybe_unused]] bool bAsync, const CubeArea<uint32>* destArea, uint32 subresource )
	{
		::UpdateSubresource( D3D11Context(), dest, src.data(), srcRowSize, destArea, subresource );
	}

	void D3D11CommandList::UpdateSubresource( Buffer* dest, const std::span<const uint8>& src, [[maybe_unused]] bool bAsync, uint32 destOffset, uint32 numByte )
	{
		::UpdateSubresource( D3D11Context(), dest, src.data(), destOffset, numByte );
	}

	void D3D11CommandList::BindPipelineState( const ComputePipelineState* pipelineState )
	{
		m_stateCache.BindPipelineState( D3D11Context(), pipelineState );
	}

	void D3D11CommandList::BindShaderResources( const ShaderBindings& shaderBindings )
	{
		m_globalConstantBuffers.AddGlobalConstantBuffers( shaderBindings );
		m_stateCache.BindShaderResources( D3D11Context(), shaderBindings );
	}

	void D3D11CommandList::SetShaderValue( const ShaderParameter& parameter, const void* value )
	{
		m_globalConstantBuffers.SetShaderValue( parameter, value );
	}

	void D3D11CommandList::Dispatch( uint32 x, uint32 y, uint32 z )
	{
		m_globalConstantBuffers.CommitShaderValue( true );
		D3D11Context().Dispatch( x, y, z );
		m_globalConstantBuffers.Reset( true );
	}

	void D3D11CommandList::DispatchRays( [[maybe_unused]] const RaytracingPipelineState* pipelineState, [[maybe_unused]] const ShaderBindings& shaderBindings, [[maybe_unused]] uint32 width, [[maybe_unused]] uint32 height, [[maybe_unused]] uint32 depth )
	{
		assert( false && "Unsupported feature in d3d11" );
	}

	void D3D11CommandList::ExecuteIndirect( IndirectCommandType type, Buffer* argument, uint64 argumentOffset )
	{
		auto d3d11Argument = static_cast<D3D11Buffer*>( argument );
		if ( d3d11Argument == nullptr )
		{
			return;
		}

		bool bCompute = ( type == IndirectCommandType::Dispatch );
		m_globalConstantBuffers.CommitShaderValue( bCompute );

		auto alignedByteOffsetForArgs = static_cast<uint32>( argumentOffset );
		if ( type == IndirectCommandType::Draw )
		{
			D3D11Context().DrawInstancedIndirect( d3d11Argument->Resource(), alignedByteOffsetForArgs );
		}
		else if ( type == IndirectCommandType::DrawIndexed )
		{
			D3D11Context().DrawIndexedInstancedIndirect( d3d11Argument->Resource(), alignedByteOffsetForArgs );
		}
		else if ( type == IndirectCommandType::Dispatch )
		{
			D3D11Context().DispatchIndirect( d3d11Argument->Resource(), alignedByteOffsetForArgs );
		}
		else
		{
			assert( false && "ExecuteIndirect - Unsupported IndirectCommandType in d3d11" );
		}

		m_globalConstantBuffers.Reset( bCompute );
	}

	void D3D11CommandList::DrawInstanced( uint32 vertexCount, uint32 numInstance, uint32 baseVertexLocation )
	{
		m_globalConstantBuffers.CommitShaderValue( false );
		D3D11Context().DrawInstanced( vertexCount, numInstance, baseVertexLocation, 0 );
		m_globalConstantBuffers.Reset( false );
	}

	void D3D11CommandList::DrawIndexedInstanced( uint32 indexCount, uint32 numInstance, uint32 startIndexLocation, uint32 baseVertexLocation )
	{
		m_globalConstantBuffers.CommitShaderValue( false );
		D3D11Context().DrawIndexedInstanced( indexCount, numInstance, startIndexLocation, baseVertexLocation, 0 );
		m_globalConstantBuffers.Reset( false );
	}

	void D3D11CommandList::DispatchMesh( [[maybe_unused]] uint32 x, [[maybe_unused]] uint32 y, [[maybe_unused]] uint32 z )
	{
		assert( false && "DispatchMesh - Unsupported function in d3d11" );
	}

	void D3D11CommandList::SetViewports( uint32 count, const CubeArea<float>* area )
	{
		m_stateCache.SetViewports( D3D11Context(), count, area );
	}

	void D3D11CommandList::SetScissorRects( uint32 count, const RectangleArea<int32>* area )
	{
		m_stateCache.SetScissorRects( D3D11Context(), count, area );
	}

	void D3D11CommandList::BindVertexBuffer( Buffer* const* vertexBuffers, uint32 startSlot, uint32 numBuffers, const uint32* strides, const uint32* pOffsets )
	{
		m_stateCache.BindVertexBuffer( D3D11Context(), vertexBuffers, startSlot, numBuffers, strides, pOffsets );
	}

	void D3D11CommandList::BindIndexBuffer( Buffer* indexBuffer, uint32 indexOffset )
	{
		m_stateCache.BindIndexBuffer( D3D11Context(), indexBuffer, indexOffset );
	}

	void D3D11CommandList::BindPipelineState( const GraphicsPipelineState* pipelineState )
	{
		m_stateCache.BindPipelineState( D3D11Context(), pipelineState );
	}

	void D3D11CommandList::BindRenderTargets( RenderTargetView** pRenderTargets, uint32 renderTargetCount, DepthStencilView* depthStencil )
	{
		m_stateCache.BindRenderTargets( D3D11Context(), pRenderTargets, renderTargetCount, depthStencil );
	}

	void D3D11CommandList::ClearRenderTarget( RenderTargetView* renderTarget )
	{
		if ( renderTarget == nullptr )
		{
			return;
		}

		auto d3d11RTV = static_cast<D3D11RenderTargetView*>( renderTarget );
		ColorF clearValue = d3d11RTV->GetClearColor();

		D3D11Context().ClearRenderTargetView( d3d11RTV->Resource(), clearValue.RGBA() );
	}

	void D3D11CommandList::ClearDepthStencil( DepthStencilView* depthStencil )
	{
		if ( depthStencil == nullptr )
		{
			return;
		}

		auto d3d11DSV = static_cast<D3D11DepthStencilView*>( depthStencil );
		float depthClearValue = d3d11DSV->GetDepthClearValue();
		uint8 stencilClearValue = d3d11DSV->GetStencilClearValue();

		D3D11Context().ClearDepthStencilView( d3d11DSV->Resource(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, depthClearValue, stencilClearValue );
	}

	void D3D11CommandList::BeginRenderPass( const RasterOutputAttachments& attachments )
	{
		for ( const RenderTargetAttachment& rtAttachment : attachments.m_rtAttachments )
		{
			if ( rtAttachment.m_loadAction == RasterOutputLoadAction::Clear )
			{
				auto d3d11RTV = static_cast<D3D11RenderTargetView*>( rtAttachment.m_view );
				if ( d3d11RTV == nullptr || d3d11RTV->Resource() == nullptr )
				{
					continue;
				}

				ColorF clearValue = d3d11RTV->GetClearColor();
				D3D11Context().ClearRenderTargetView( d3d11RTV->Resource(), clearValue.RGBA() );
			}
		}

		if ( attachments.m_dsAttachment.m_loadAction == RasterOutputLoadAction::Clear )
		{
			auto d3d11DSV = static_cast<D3D11DepthStencilView*>( attachments.m_dsAttachment.m_view );
			if ( d3d11DSV && d3d11DSV->Resource() )
			{
				float depthClearValue = d3d11DSV->GetDepthClearValue();
				uint8 stencilClearValue = d3d11DSV->GetStencilClearValue();

				D3D11Context().ClearDepthStencilView( d3d11DSV->Resource(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, depthClearValue, stencilClearValue );
			}
		}
	}

	void D3D11CommandList::EndRenderPass()
	{
	}

	bool D3D11CommandList::CaptureTexture( Texture* texture, DirectX::ScratchImage& outResult )
	{
		if ( texture == nullptr )
		{
			return false;
		}

		auto resource = static_cast<ID3D11Resource*>( texture->Resource() );
		if ( resource == nullptr )
		{
			return false;
		}

		ID3D11Device* pDevice = &D3D11Device();
		ID3D11DeviceContext* pDeviceContext = &D3D11Context();

		return SUCCEEDED( DirectX::CaptureTexture( pDevice, pDeviceContext, resource, outResult ) );
	}

	void D3D11CommandList::Initialize()
	{
		m_globalConstantBuffers.Initialize();

		D3D11Context().QueryInterface( IID_PPV_ARGS( m_annotation.GetAddressOf() ) );
	}

	ICommandList& D3D11CommandList::GetParallelCommandList()
	{
		if ( m_numUsedParallelCommandList >= m_parallelCommandLists.size() )
		{
			auto newCommandList = new D3D11ParallelCommandList();
			newCommandList->Initialize();
			newCommandList->Prepare();

			m_parallelCommandLists.push_back( newCommandList );
		}

		return *m_parallelCommandLists[m_numUsedParallelCommandList++];
	}

	D3D11CommandList::D3D11CommandList( D3D11CommandList&& other ) noexcept
	{
		*this = std::move( other );
	}

	D3D11CommandList& D3D11CommandList::operator=( D3D11CommandList&& other ) noexcept
	{
		if ( this != &other )
		{
			m_stateCache = std::move( other.m_stateCache );
			m_globalConstantBuffers = std::move( other.m_globalConstantBuffers );
			m_numUsedParallelCommandList = other.m_numUsedParallelCommandList;
			m_parallelCommandLists = std::move( other.m_parallelCommandLists );
		}

		return *this;
	}

	D3D11CommandList::~D3D11CommandList()
	{
		for ( ICommandList* commandList : m_parallelCommandLists )
		{
			delete commandList;
		}
		m_parallelCommandLists.clear();
	}

	void D3D11ParallelCommandList::Prepare()
	{
		m_globalConstantBuffers.Prepare();
	}

	void D3D11ParallelCommandList::AddTransition( [[maybe_unused]] const ResourceTransition& transition )
	{
		// Do Nothing
	}

	void D3D11ParallelCommandList::AddUavBarrier( [[maybe_unused]] const UavBarrier& uavBarrier )
	{
		// Do Nothing
	}

	void D3D11ParallelCommandList::BeginQuery( void* rawQuery )
	{
		auto d3d11Query = static_cast<ID3D11Query*>( rawQuery );
		m_pContext->Begin( d3d11Query );
	}

	void D3D11ParallelCommandList::EndQuery( void* rawQuery )
	{
		auto d3d11Query = static_cast<ID3D11Query*>( rawQuery );
		m_pContext->End( d3d11Query );
	}

	void D3D11ParallelCommandList::BeginEvent( const char* eventName )
	{
		assert( m_annotation.Get() != nullptr );

		constexpr uint32 MaxLen = 256;
		static wchar_t EventName[MaxLen] = {};

		ToWideChar( EventName, MaxLen, eventName );
		m_annotation->BeginEvent( EventName );
	}

	void D3D11ParallelCommandList::EndEvent()
	{
		assert( m_annotation.Get() != nullptr );

		m_annotation->EndEvent();
	}

	void D3D11ParallelCommandList::Commit()
	{
		if ( m_pCommandList )
		{
			D3D11Context().ExecuteCommandList( m_pCommandList.Get(), false );
			m_pCommandList = nullptr;
		}
	}

	void D3D11ParallelCommandList::CopyResource( Texture* dest, Texture* src, [[maybe_unused]] bool bAsync )
	{
		if ( dest == nullptr || src == nullptr )
		{
			assert( "Can't copy with null resource" );
			return;
		}

		ID3D11Resource* destResource = nullptr;
		ID3D11Resource* srcResource = nullptr;

		if ( auto destTexture = static_cast<TextureBase*>( dest ) )
		{
			destResource = static_cast<ID3D11Resource*>( destTexture->Resource() );
		}

		if ( auto srcTexture = static_cast<TextureBase*>( src ) )
		{
			srcResource = static_cast<ID3D11Resource*>( srcTexture->Resource() );
		}

		m_pContext->CopyResource( destResource, srcResource );
	}

	void D3D11ParallelCommandList::CopyResource( Buffer* dest, Buffer* src, [[maybe_unused]] bool bAsync, uint32 numByte )
	{
		if ( dest == nullptr || src == nullptr )
		{
			assert( "Can't copy with null resource" );
			return;
		}

		ID3D11Resource* destResource = nullptr;
		ID3D11Resource* srcResource = nullptr;

		if ( auto destBuffer = static_cast<D3D11Buffer*>( dest ) )
		{
			destResource = destBuffer->Resource();
		}

		if ( auto srcBuffer = static_cast<D3D11Buffer*>( src ) )
		{
			srcResource = srcBuffer->Resource();
		}

		const BufferDesc& destDesc = dest->GetDesc();
		const BufferDesc& srcDesc = src->GetDesc();

		if ( ( numByte == 0 )
			|| ( ( destDesc.m_stride * destDesc.m_stride ) == ( srcDesc.m_stride * srcDesc.m_stride ) ) )
		{
			m_pContext->CopyResource( destResource, srcResource );
		}
		else
		{
			D3D11_BOX srcBox = {
				.left = 0,
				.top = 0,
				.front = 0,
				.right = numByte,
				.bottom = 1,
				.back = 1,
			};

			m_pContext->CopySubresourceRegion( destResource, 0, 0, 0, 0, srcResource, 0, &srcBox );
		}
	}

	void D3D11ParallelCommandList::UpdateSubresource( Texture* dest, const std::span<const uint8>& src, uint32 srcRowSize, [[maybe_unused]] bool bAsync, const CubeArea<uint32>* destArea, uint32 subresource )
	{
		::UpdateSubresource( *m_pContext.Get(), dest, src.data(), srcRowSize, destArea, subresource);
	}

	void D3D11ParallelCommandList::UpdateSubresource( Buffer* dest, const std::span<const uint8>& src, [[maybe_unused]] bool bAsync, uint32 destOffset, uint32 numByte )
	{
		::UpdateSubresource( *m_pContext.Get(), dest, src.data(), destOffset, numByte );
	}

	void D3D11ParallelCommandList::BindPipelineState( const ComputePipelineState* pipelineState )
	{
		m_stateCache.BindPipelineState( *m_pContext.Get(), pipelineState );
	}

	void D3D11ParallelCommandList::BindShaderResources( const ShaderBindings& shaderBindings )
	{
		m_globalConstantBuffers.AddGlobalConstantBuffers( shaderBindings );
		m_stateCache.BindShaderResources( *m_pContext.Get(), shaderBindings );
	}

	void D3D11ParallelCommandList::SetShaderValue( const ShaderParameter& parameter, const void* value )
	{
		m_globalConstantBuffers.SetShaderValue( parameter, value );
	}

	void D3D11ParallelCommandList::Dispatch( uint32 x, uint32 y, uint32 z )
	{
		m_globalConstantBuffers.CommitShaderValue( true );
		m_pContext->Dispatch( x, y, z );
		m_globalConstantBuffers.Reset( true );
	}

	void D3D11ParallelCommandList::DispatchRays( [[maybe_unused]] const RaytracingPipelineState* pipelineState, [[maybe_unused]] const ShaderBindings& shaderBindings, [[maybe_unused]] uint32 width, [[maybe_unused]] uint32 height, [[maybe_unused]] uint32 depth )
	{
		assert( false && "Unsupported feature in d3d11" );
	}

	void D3D11ParallelCommandList::ExecuteIndirect( IndirectCommandType type, Buffer* argument, uint64 argumentOffset )
	{
		auto d3d11Argument = static_cast<D3D11Buffer*>( argument );
		if ( d3d11Argument == nullptr )
		{
			return;
		}

		bool bCompute = ( type == IndirectCommandType::Dispatch );
		m_globalConstantBuffers.CommitShaderValue( bCompute );

		auto alignedByteOffsetForArgs = static_cast<uint32>( argumentOffset );
		if ( type == IndirectCommandType::Draw )
		{
			m_pContext->DrawInstancedIndirect( d3d11Argument->Resource(), alignedByteOffsetForArgs );
		}
		else if ( type == IndirectCommandType::DrawIndexed )
		{
			m_pContext->DrawIndexedInstancedIndirect( d3d11Argument->Resource(), alignedByteOffsetForArgs );
		}
		else if ( type == IndirectCommandType::Dispatch )
		{
			m_pContext->DispatchIndirect( d3d11Argument->Resource(), alignedByteOffsetForArgs );
		}
		else
		{
			assert( false && "ExecuteIndirect - Unsupported IndirectCommandType in d3d11" );
		}

		m_globalConstantBuffers.Reset( bCompute );
	}

	void D3D11ParallelCommandList::DrawInstanced( uint32 vertexCount, uint32 numInstance, uint32 baseVertexLocation )
	{
		m_globalConstantBuffers.CommitShaderValue( false );
		m_pContext->DrawInstanced( vertexCount, numInstance, baseVertexLocation, 0 );
		m_globalConstantBuffers.Reset( false );
	}

	void D3D11ParallelCommandList::DrawIndexedInstanced( uint32 indexCount, uint32 numInstance, uint32 startIndexLocation, uint32 baseVertexLocation )
	{
		m_globalConstantBuffers.CommitShaderValue( false );
		m_pContext->DrawIndexedInstanced( indexCount, numInstance, startIndexLocation, baseVertexLocation, 0 );
		m_globalConstantBuffers.Reset( false );
	}

	void D3D11ParallelCommandList::DispatchMesh( [[maybe_unused]] uint32 x, [[maybe_unused]] uint32 y, [[maybe_unused]] uint32 z )
	{
		assert( false && "DispatchMesh - Unsupported function in d3d11" );
	}

	void D3D11ParallelCommandList::SetViewports( uint32 count, const CubeArea<float>* areas )
	{
		m_stateCache.SetViewports( *m_pContext.Get(), count, areas );
	}

	void D3D11ParallelCommandList::SetScissorRects( uint32 count, const RectangleArea<int32>* areas )
	{
		m_stateCache.SetScissorRects( *m_pContext.Get(), count, areas );
	}

	void D3D11ParallelCommandList::BindVertexBuffer( Buffer* const* vertexBuffers, uint32 startSlot, uint32 numBuffers, const uint32* strides, const uint32* pOffsets )
	{
		m_stateCache.BindVertexBuffer( *m_pContext.Get(), vertexBuffers, startSlot, numBuffers, strides, pOffsets );
	}

	void D3D11ParallelCommandList::BindIndexBuffer( Buffer* indexBuffer, uint32 indexOffset )
	{
		m_stateCache.BindIndexBuffer( *m_pContext.Get(), indexBuffer, indexOffset );
	}

	void D3D11ParallelCommandList::BindPipelineState( const GraphicsPipelineState* pipelineState )
	{
		m_stateCache.BindPipelineState( *m_pContext.Get(), pipelineState );
	}

	void D3D11ParallelCommandList::BindRenderTargets( RenderTargetView** pRenderTargets, uint32 renderTargetCount, DepthStencilView* depthStencil )
	{
		m_stateCache.BindRenderTargets( *m_pContext.Get(), pRenderTargets, renderTargetCount, depthStencil );
	}

	void D3D11ParallelCommandList::ClearRenderTarget( RenderTargetView* renderTarget )
	{
		ID3D11RenderTargetView* rtvs = nullptr;
		ColorF clearValue;

		if ( auto d3d11RTV = static_cast<D3D11RenderTargetView*>( renderTarget ) )
		{
			rtvs = d3d11RTV->Resource();
			clearValue = d3d11RTV->GetClearColor();
		}

		if ( rtvs == nullptr )
		{
			return;
		}

		m_pContext->ClearRenderTargetView( rtvs, clearValue.RGBA() );
	}

	void D3D11ParallelCommandList::ClearDepthStencil( DepthStencilView* depthStencil )
	{
		if ( depthStencil == nullptr )
		{
			return;
		}

		auto d3d11DSV = static_cast<D3D11DepthStencilView*>( depthStencil );
		float depthClearValue = d3d11DSV->GetDepthClearValue();
		uint8 stencilClearValue = d3d11DSV->GetStencilClearValue();

		m_pContext->ClearDepthStencilView( d3d11DSV->Resource(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, depthClearValue, stencilClearValue );
	}

	void D3D11ParallelCommandList::BeginRenderPass( const RasterOutputAttachments& attachments )
	{
		for ( const RenderTargetAttachment& rtAttachment : attachments.m_rtAttachments )
		{
			if ( rtAttachment.m_loadAction == RasterOutputLoadAction::Clear )
			{
				auto d3d11RTV = static_cast<D3D11RenderTargetView*>( rtAttachment.m_view );
				if ( d3d11RTV == nullptr || d3d11RTV->Resource() == nullptr )
				{
					continue;
				}

				ColorF clearValue = d3d11RTV->GetClearColor();
				m_pContext->ClearRenderTargetView( d3d11RTV->Resource(), clearValue.RGBA() );
			}
		}

		if ( attachments.m_dsAttachment.m_loadAction == RasterOutputLoadAction::Clear )
		{
			auto d3d11DSV = static_cast<D3D11DepthStencilView*>( attachments.m_dsAttachment.m_view );
			if ( d3d11DSV && d3d11DSV->Resource() )
			{
				float depthClearValue = d3d11DSV->GetDepthClearValue();
				uint8 stencilClearValue = d3d11DSV->GetStencilClearValue();

				m_pContext->ClearDepthStencilView( d3d11DSV->Resource(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, depthClearValue, stencilClearValue );
			}
		}
	}

	void D3D11ParallelCommandList::EndRenderPass()
	{
	}

	bool D3D11ParallelCommandList::CaptureTexture( [[maybe_unused]] Texture* texture, [[maybe_unused]]  DirectX::ScratchImage& outResult )
	{
		assert( false && "Not Implemented" );
		return false;
	}

	void D3D11ParallelCommandList::Close()
	{
		m_pContext->FinishCommandList( false, m_pCommandList.GetAddressOf() );
	}

	void D3D11ParallelCommandList::Initialize()
	{
		[[maybe_unused]] HRESULT hr = D3D11Device().CreateDeferredContext( 0, &m_pContext );
		assert( SUCCEEDED( hr ) );

		m_globalConstantBuffers.Initialize();

		D3D11Context().QueryInterface( IID_PPV_ARGS( m_annotation.GetAddressOf() ) );
	}
}
