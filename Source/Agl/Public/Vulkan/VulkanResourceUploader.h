#pragma once

#include "VulkanBuffer.h"
#include "VulkanCommandList.h"
#include "VulkanTexture.h"

namespace agl
{
    class VulkanResourceUploader;

    class VulkanUploadContext final
    {
    public:
        void Prepare();

        void RecordUploadCommand( VulkanBuffer& dest, const std::span<const uint8>& data, uint32 destOffset, uint32 numByte );
        void RecordUploadCommand( VulkanTexture& dest, const std::span<const uint8>& data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource );

        bool IsFinished() const;

        VulkanUploadContext* m_next = nullptr;

    private:
        friend VulkanResourceUploader;

        void OnUploadFinished() const;

        VkCommandBuffer CommandBuffer() const;
        VkFence Fence() const;

        std::vector<RefHandle<Buffer>, InlineAllocator<RefHandle<Buffer>, 1>> m_intermediateResources;
        RefHandle<GpuResource> m_destResource;

        VulkanCommandListResource m_cmdListResource;

        ResourceState m_initialState = ResourceState::Common;
    };

    class VulkanResourceUploader final
    {
    public:
        void Prepare();

        void Begin( VulkanBuffer& dest, ResourceState initialState = ResourceState::Common );
        void Begin( VulkanTexture& dest, ResourceState initialState = ResourceState::Common );
        void End();

        void UploadBuffer( const std::span<const uint8>& data, uint32 destOffset = 0, uint32 numByte = 0 ) const;
        void UploadTexture( const std::span<const uint8>& data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea = nullptr, uint32 subresource = 0 ) const;

    private:
        void AcquireUploadContext( GpuResource& dest, ResourceState initialState );

        FixedBlockMemoryPool<VulkanUploadContext> m_uploadContextPool;

        VulkanUploadContext* m_pendingListForUpload = nullptr;
        VulkanUploadContext* m_curUploadContext = nullptr;
    };
}
