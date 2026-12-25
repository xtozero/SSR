#include "D3D12ResourceUploader.h"

#include "D3D12Api.h"

#include <cassert>
#include <tchar.h>

namespace agl
{
	void D3D12UploadContext::Prepare()
	{
		m_cmdListResource = D3D12CmdPool( D3D12_COMMAND_LIST_TYPE_COPY ).GetCommandList();
	}

	void D3D12UploadContext::RecordUploadCommand( D3D12Buffer& dest, const std::span<const uint8>& data, uint32 destOffset, uint32 numByte )
	{
		assert( m_destResource.Get() == nullptr );

		if ( numByte == 0 )
		{
			numByte = std::min( static_cast<uint32>( data.size() ), dest.Size() );
		}

		BufferDesc desc = {
			.m_stride = numByte,
			.m_count = 1,
			.m_access = ResourceAccess::Upload,
			.m_bindType = ResourceBindType::CopySource,
			.m_miscFlag = ResourceMisc::Intermediate,
			.m_format = ResourceFormat::Unknown
		};

		auto intermediateResource = Buffer::Create( desc, "Uploader.Buffer.Intermediate" );

		auto resource = static_cast<ID3D12Resource*>( intermediateResource->Resource() );
		void* mappedData = nullptr;
		[[maybe_unused]] HRESULT hr = resource->Map( 0, nullptr, &mappedData );
		assert( SUCCEEDED( hr ) );

		std::memcpy( mappedData, data.data(), numByte );

		resource->Unmap( 0, nullptr );

		CommandList()->CopyBufferRegion( dest.Resource(), destOffset, resource, 0, numByte );

		CommandList()->Close();

		m_destResource = &dest;
		m_srcResource = intermediateResource.Get();
	}

	void D3D12UploadContext::RecordUploadCommand( D3D12Texture& dest, const std::span<const uint8>& data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource )
	{
		assert( m_destResource.Get() == nullptr );

		auto intermediate = CreateIntermediateInfo( dest, data, srcRowSize, pDestArea, subresource );

		D3D12_TEXTURE_COPY_LOCATION destLocation = {
			.pResource = static_cast<ID3D12Resource*>( dest.Resource() ),
			.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
			.SubresourceIndex = subresource
		};

		D3D12_TEXTURE_COPY_LOCATION srcLocation = {
			.pResource = static_cast<ID3D12Resource*>( intermediate.m_buffer->Resource() ),
			.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT,
			.PlacedFootprint = intermediate.m_layout
		};

		CommandList()->CopyTextureRegion(
			&destLocation,
			intermediate.m_destArea.m_left,
			intermediate.m_destArea.m_top,
			intermediate.m_destArea.m_front,
			&srcLocation,
			nullptr
		);

		CommandList()->Close();

		m_destResource = &dest;
		m_srcResource = intermediate.m_buffer.Get();
	}

	void D3D12UploadContext::RecordCopyCommand( D3D12Buffer& dest, D3D12Buffer& src, uint32 numByte )
	{
		assert( dest.Resource() != nullptr );
		assert( src.Resource() != nullptr );

		if ( ( numByte == 0 )
			|| ( dest.Size() == src.Size() ) )
		{
			CommandList()->CopyResource( dest.Resource(), src.Resource() );
		}
		else
		{
			CommandList()->CopyBufferRegion( dest.Resource(), 0, src.Resource(), 0, numByte );
		}

		CommandList()->Close();

		m_destResource = &dest;
		m_srcResource = &src;
	}

	void D3D12UploadContext::RecordCopyCommand( D3D12Texture& dest, D3D12Texture& src )
	{
		assert( dest.Resource() != nullptr );
		assert( src.Resource() != nullptr );

		if ( HasAnyFlags( dest.GetDesc().m_access, ResourceAccess::CpuRead ) )
		{
			D3D12_PLACED_SUBRESOURCE_FOOTPRINT layout = {};
			uint32 numRows = 0;
			uint64 rowSize = 0;
			uint64 totalSize = 0;

			D3D12Device().GetCopyableFootprints( &src.GetD3DDesc(), 0, 1, 0, &layout, &numRows, &rowSize, &totalSize );

			D3D12_TEXTURE_COPY_LOCATION destLocation = {
				.pResource = static_cast<ID3D12Resource*>( dest.Resource() ),
				.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT,
				.PlacedFootprint = layout
			};

			D3D12_TEXTURE_COPY_LOCATION srcLocation = {
				.pResource = static_cast<ID3D12Resource*>( src.Resource() ),
				.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
				.SubresourceIndex = 0
			};

			CommandList()->CopyTextureRegion( &destLocation, 0, 0, 0, &srcLocation, nullptr );
		}
		else
		{
			CommandList()->CopyResource( static_cast<ID3D12Resource*>( dest.Resource() ), static_cast<ID3D12Resource*>( src.Resource() ) );
		}

		CommandList()->Close();

		m_destResource = &dest;
		m_srcResource = &src;
	}

	bool D3D12UploadContext::IsFinished() const
	{
		return Fence()->GetCompletedValue() > 0;
	}

	ID3D12GraphicsCommandList6* D3D12UploadContext::CommandList() const
	{
		return m_cmdListResource.m_commandList.Get();
	}

	ID3D12Fence* D3D12UploadContext::Fence() const
	{
		return m_cmdListResource.m_fence.Get();
	}

	bool D3D12ResourceUploader::Initialize()
	{
		ID3D12Device& device = D3D12Device();

		HRESULT hr = device.CreateFence( m_uploadFenceValue, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS( m_uploadFence.GetAddressOf() ) );
		if ( FAILED( hr ) )
		{
			return false;
		}

		++m_uploadFenceValue;

		m_uploadFenceEvent = CreateEvent( nullptr, false, false, _T( "Upload Fence Event" ) );
		if ( m_uploadFenceEvent == nullptr )
		{
			return false;
		}

		return true;
	}

	void D3D12ResourceUploader::Prepare()
	{
		D3D12UploadContext* pUploadContext = m_pendingListForUpload;
		while ( pUploadContext != nullptr )
		{
			if ( pUploadContext->IsFinished() )
			{
				D3D12UploadContext* deleteTarget = pUploadContext;
				pUploadContext = pUploadContext->m_next;

				SLinkedList::Remove( m_pendingListForUpload, deleteTarget );

				std::destroy_at( deleteTarget );
				m_uploadContextPool.Deallocate( deleteTarget );
			}
			else
			{
				pUploadContext = pUploadContext->m_next;
			}
		}

		if ( m_pendingListForUpload != nullptr )
		{
			uint64 fenceValue = m_uploadFenceValue;
			++m_uploadFenceValue;

			[[maybe_unused]] HRESULT hr = D3D12CopyCommandQueue().Signal( m_uploadFence.Get(), fenceValue );
			assert( SUCCEEDED( hr ) );

			D3D12DirectCommandQueue().Wait( m_uploadFence.Get(), fenceValue );
		}
	}

	void D3D12ResourceUploader::Begin( D3D12Buffer& dest, ResourceState initialState )
	{
		assert( m_curUploadContext == nullptr );

		AcquireUplaodContext( dest, initialState );
	}

	void D3D12ResourceUploader::Begin( D3D12Texture& dest, ResourceState initialState )
	{
		assert( m_curUploadContext == nullptr );

		AcquireUplaodContext( dest, initialState );
	}

	void D3D12ResourceUploader::End()
	{
		assert( m_curUploadContext != nullptr );

		m_curUploadContext->CommandList()->Close();

		ID3D12CommandList* commandList[] = { m_curUploadContext->CommandList() };
		D3D12CopyCommandQueue().ExecuteCommandLists( 1, commandList );
		D3D12CopyCommandQueue().Signal( m_curUploadContext->Fence(), 1 );

		m_curUploadContext = nullptr;
	}

	void D3D12ResourceUploader::Upload( D3D12Buffer& dest, const std::span<const uint8>& data, uint32 destOffset, uint32 numByte )
	{
		D3D12UploadContext& context = *m_uploadContextPool.Allocate();
		std::construct_at( &context );

		SLinkedList::AddToHead( m_pendingListForUpload, &context );
		context.Prepare();
		context.RecordUploadCommand( dest, data, destOffset, numByte );

		ID3D12CommandList* commandList[] = { context.CommandList() };
		D3D12CopyCommandQueue().ExecuteCommandLists( 1, commandList );
		D3D12CopyCommandQueue().Signal( context.Fence(), 1 );
	}

	void D3D12ResourceUploader::Upload( D3D12Texture& dest, const std::span<const uint8>& data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource )
	{
		D3D12UploadContext& context = *m_uploadContextPool.Allocate();
		std::construct_at( &context );

		SLinkedList::AddToHead( m_pendingListForUpload, &context );
		context.Prepare();
		context.RecordUploadCommand( dest, data, srcRowSize, pDestArea, subresource );

		ID3D12CommandList* commandList[] = { context.CommandList() };
		D3D12CopyCommandQueue().ExecuteCommandLists( 1, commandList );
		D3D12CopyCommandQueue().Signal( context.Fence(), 1 );
	}

	void D3D12ResourceUploader::Copy( D3D12Buffer& dest, D3D12Buffer& src, uint32 numByte )
	{
		D3D12UploadContext& context = *m_uploadContextPool.Allocate();
		std::construct_at( &context );

		SLinkedList::AddToHead( m_pendingListForUpload, &context );
		context.Prepare();
		context.RecordCopyCommand( dest, src, numByte );

		ID3D12CommandList* commandList[] = { context.CommandList() };
		D3D12CopyCommandQueue().ExecuteCommandLists( 1, commandList );
		D3D12CopyCommandQueue().Signal( context.Fence(), 1 );

		if ( HasAnyFlags( dest.GetDesc().m_access, ResourceAccess::CpuRead ) )
		{
			WaitUntilCompleted();
		}
	}

	void D3D12ResourceUploader::Copy( D3D12Texture& dest, D3D12Texture& src )
	{
		D3D12UploadContext& context = *m_uploadContextPool.Allocate();
		std::construct_at( &context );

		SLinkedList::AddToHead( m_pendingListForUpload, &context );
		context.Prepare();
		context.RecordCopyCommand( dest, src );

		ID3D12CommandList* commandList[] = { context.CommandList() };
		D3D12CopyCommandQueue().ExecuteCommandLists( 1, commandList );
		D3D12CopyCommandQueue().Signal( context.Fence(), 1 );

		if ( HasAnyFlags( dest.GetDesc().m_access, ResourceAccess::CpuRead ) )
		{
			WaitUntilCompleted();
		}
	}

	void D3D12ResourceUploader::WaitUntilCompleted()
	{
		uint64 fenceValue = m_uploadFenceValue;
		++m_uploadFenceValue;

		[[maybe_unused]] HRESULT hr = D3D12CopyCommandQueue().Signal( m_uploadFence.Get(), fenceValue );
		assert( SUCCEEDED( hr ) );

		if ( m_uploadFence->GetCompletedValue() < fenceValue )
		{
			hr = m_uploadFence->SetEventOnCompletion( fenceValue, m_uploadFenceEvent );
			assert( SUCCEEDED( hr ) );
			WaitForSingleObject( m_uploadFenceEvent, INFINITE );
		}

		while ( m_pendingListForUpload != nullptr )
		{
			D3D12UploadContext& context = *m_pendingListForUpload;
			SLinkedList::Remove( m_pendingListForUpload, m_pendingListForUpload );
			std::destroy_at( &context );

			m_uploadContextPool.Deallocate( &context );
		}
	}

	D3D12ResourceUploader::~D3D12ResourceUploader()
	{
		CloseHandle( m_uploadFenceEvent );
	}

	void D3D12ResourceUploader::AcquireUplaodContext( GpuResource& dest, ResourceState initialState )
	{
		D3D12UploadContext& context = *m_uploadContextPool.Allocate();
		std::construct_at( &context );
		context.m_destResource = &dest;
		// context.m_initialState = initialState;

		SLinkedList::AddToHead( m_pendingListForUpload, &context );
		context.Prepare();

		m_curUploadContext = &context;
	}

	IntermediateInfo CreateIntermediateInfo( const D3D12Texture& dest, const std::span<const uint8>& data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource )
	{
		IntermediateInfo intermediate;

		const TextureDesc& destDesc = dest.GetDesc();
		bool bIsTexture3D = HasAnyFlags( destDesc.m_miscFlag, ResourceMisc::Texture3D );

		if ( pDestArea == nullptr )
		{
			intermediate.m_destArea = {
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
			intermediate.m_destArea = *pDestArea;
		}

		uint32 numRows = 0;
		uint64 rowSize = 0;
		uint64 totalSize = 0;

		D3D12Device().GetCopyableFootprints( &dest.GetD3DDesc(), subresource, 1, 0, &intermediate.m_layout, &numRows, &rowSize, &totalSize );

		BufferDesc desc = {
			.m_stride = static_cast<uint32>( totalSize ),
			.m_count = 1,
			.m_access = ResourceAccess::Upload,
			.m_bindType = ResourceBindType::CopySource,
			.m_miscFlag = ResourceMisc::Intermediate,
			.m_format = ResourceFormat::Unknown
		};

		intermediate.m_buffer = Buffer::Create( desc, "Uploader.Texture.Intermediate" );

		auto resource = static_cast<ID3D12Resource*>( intermediate.m_buffer->Resource() );
		uint8* mappedData = nullptr;
		[[maybe_unused]] HRESULT hr = resource->Map( 0, nullptr, reinterpret_cast<void**>( &mappedData ) );
		assert( SUCCEEDED( hr ) );

		const uint8* srcData = data.data();

		for ( uint32 z = 0, zEnd = intermediate.m_destArea.m_back - intermediate.m_destArea.m_front; z < zEnd; ++z )
		{
			auto row = mappedData;
			for ( uint32 y = 0, yEnd = numRows; y < yEnd; ++y )
			{
				std::memcpy( row, srcData, srcRowSize );
				srcData += srcRowSize;
				row += intermediate.m_layout.Footprint.RowPitch;
			}
			mappedData += ( numRows * intermediate.m_layout.Footprint.RowPitch );
		}

		resource->Unmap( 0, nullptr );

		return intermediate;
	}
}
