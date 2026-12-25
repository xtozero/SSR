#pragma once

#include "D3D12Buffer.h"
#include "D3D12CommandList.h"
#include "D3D12Texture.h"

#include "FixedBlockMemoryPool.h"

#include "RefHandle.h"

#include <d3d12.h>
#include <span>
#include <wrl/client.h>

namespace agl
{
	class D3D12ResourceUploader;

	class D3D12UploadContext final
	{
	public:
		void Prepare();

		void RecordUploadCommand( D3D12Buffer& dest, const std::span<const uint8>& data, uint32 destOffset, uint32 numByte );
		void RecordUploadCommand( D3D12Texture& dest, const std::span<const uint8>& data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource );
		void RecordCopyCommand( D3D12Buffer& dest, D3D12Buffer& src, uint32 numByte );
		void RecordCopyCommand( D3D12Texture& dest, D3D12Texture& src );

		bool IsFinished() const;

		~D3D12UploadContext() = default;

		D3D12UploadContext* m_next = nullptr;

	private:
		friend D3D12ResourceUploader;

		ID3D12GraphicsCommandList6* CommandList() const;
		ID3D12Fence* Fence() const;

		RefHandle<GpuResource> m_srcResource;
		RefHandle<GpuResource> m_destResource;

		D3D12CommandListResource m_cmdListResource;
	};

	class D3D12ResourceUploader final
	{
	public:
		bool Initialize();
		void Prepare();

		void Begin( D3D12Buffer& dest, ResourceState initialState = ResourceState::Common );
		void Begin( D3D12Texture& dest, ResourceState initialState = ResourceState::Common );
		void End();

		void Upload( D3D12Buffer& dest, const std::span<const uint8>& data, uint32 destOffset = 0, uint32 numByte = 0 );
		void Upload( D3D12Texture& dest, const std::span<const uint8>& data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea = nullptr, uint32 subresource = 0 );
		void Copy( D3D12Buffer& dest, D3D12Buffer& src, uint32 numByte );
		void Copy( D3D12Texture& dest, D3D12Texture& src );

		void WaitUntilCompleted();

		~D3D12ResourceUploader();

	private:
		void AcquireUplaodContext( GpuResource& dest, ResourceState initialState );

		Microsoft::WRL::ComPtr<ID3D12Fence> m_uploadFence;
		uint64 m_uploadFenceValue = 0;
		HANDLE m_uploadFenceEvent = nullptr;

		FixedBlockMemoryPool<D3D12UploadContext> m_uploadContextPool;

		D3D12UploadContext* m_pendingListForUpload = nullptr;
		D3D12UploadContext* m_curUploadContext = nullptr;
	};

	struct IntermediateInfo
	{
		RefHandle<Buffer> m_buffer;
		D3D12_PLACED_SUBRESOURCE_FOOTPRINT m_layout = {};
		CubeArea<uint32> m_destArea = {};
	};
	IntermediateInfo CreateIntermediateInfo( const D3D12Texture& dest, const std::span<const uint8>& data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource );
}
