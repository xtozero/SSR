#include "VulkanResourceUploader.h"

#include "VulkanApi.h"

namespace agl
{
    void VulkanUploadContext::Prepare()
    {
        m_cmdListResource = VulkanCmdPool( CommandListType::Copy ).GetCommandList();

        VkCommandBufferBeginInfo beginInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        };

        VkResult result = vkBeginCommandBuffer( m_cmdListResource.m_commandBuffer, &beginInfo );
        assert( result == VK_SUCCESS );
    }

    void VulkanUploadContext::RecordUploadCommand( VulkanBuffer& dest, const void* data, uint32 destOffset, uint32 numByte )
    {
        assert( m_destResource.Get() == nullptr );

        m_destResource = &dest;

        if ( numByte == 0 )
        {
            numByte = dest.Size();
        }

        BufferDesc desc = {
            .m_stride = numByte,
            .m_count = 1,
            .m_access = ResourceAccess::Upload,
            .m_bindType = ResourceBindType::CopySource,
            .m_miscFlag = ResourceMisc::Intermediate,
            .m_format = ResourceFormat::Unknown
        };

        m_intermediateResource = Buffer::Create( desc, "Uploader.Buffer.Intermediate" );

        auto intermediate = RefStaticCast<VulkanBuffer>( m_intermediateResource );
        void* mappedData = intermediate->Lock().m_data;

        std::memcpy( mappedData, data, numByte );

        intermediate->UnLock();

        VkBufferCopy2 copyRegion = {
            .sType = VK_STRUCTURE_TYPE_BUFFER_COPY_2,
            .srcOffset = 0,
            .dstOffset = destOffset,
            .size = numByte,
        };

        VkCopyBufferInfo2 copyInfo = {
            .sType = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2,
            .srcBuffer = intermediate->Resource(),
            .dstBuffer = dest.Resource(),
            .regionCount = 1,
            .pRegions = &copyRegion,
        };

        vkCmdCopyBuffer2( m_cmdListResource.m_commandBuffer, &copyInfo );

        vkEndCommandBuffer( m_cmdListResource.m_commandBuffer );
    }

    void VulkanUploadContext::RecordUploadCommand( VulkanTexture& dest, const void* data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource )
    {
        assert( m_destResource.Get() == nullptr );

        m_destResource = &dest;

        auto vulkanImage = static_cast<VkImage>( dest.Resource() );
        ResourceState beforeState = dest.GetResourceState();

        if ( beforeState != ResourceState::CopyDest )
        {
            VkImageMemoryBarrier2 barrier = {
                .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
                .srcStageMask = VulkanFlagConverter::ConvertToPipelineStageFlags2( beforeState ),
                .srcAccessMask = VulkanFlagConverter::ConvertToAccessFlags2( beforeState ),
                .dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                .dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,
                .oldLayout = VulkanFlagConverter::ConvertToImageLayout( beforeState ),
                .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                .image = vulkanImage,
                .subresourceRange = {
                    .aspectMask = VulkanFlagConverter::ConvertToImageAspectFlags( ResourceState::CopyDest ),
                    .baseMipLevel = 0,
                    .levelCount = VK_REMAINING_MIP_LEVELS,
                    .baseArrayLayer = 0,
                    .layerCount = VK_REMAINING_ARRAY_LAYERS,
                }
            };

            VkDependencyInfo dependencyInfo = {
                .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
                .imageMemoryBarrierCount = 1,
                .pImageMemoryBarriers = &barrier,
            };

            vkCmdPipelineBarrier2(  m_cmdListResource.m_commandBuffer, &dependencyInfo );
        }

        const TextureDesc& texDesc = dest.GetDesc();

        VkOffset3D offset = {
            .x =0,
            .y = 0,
            .z = 0,
        };

        VkExtent3D extent = {
            .width = texDesc.m_width,
            .height = texDesc.m_height,
            .depth = IsTexture2D( texDesc ) ? 1 : texDesc.m_depth,
        };

        if ( pDestArea )
        {
            offset.x = pDestArea->m_left;
            offset.y = pDestArea->m_top;
            offset.z = pDestArea->m_front;

            extent.width = pDestArea->m_right - pDestArea->m_left;
            extent.height = pDestArea->m_bottom - pDestArea->m_top;
            extent.depth = pDestArea->m_back - pDestArea->m_front;
        }

        uint32 numByte = srcRowSize * extent.height * extent.depth;

        BufferDesc desc = {
            .m_stride = numByte,
            .m_count = 1,
            .m_access = ResourceAccess::Upload,
            .m_bindType = ResourceBindType::CopySource,
            .m_miscFlag = ResourceMisc::Intermediate,
            .m_format = ResourceFormat::Unknown
        };

        m_intermediateResource = Buffer::Create( desc, "Uploader.Buffer.Intermediate" );

        auto intermediate = RefStaticCast<VulkanBuffer>( m_intermediateResource );
        void* mappedData = intermediate->Lock().m_data;

        std::memcpy( mappedData, data, numByte );

        intermediate->UnLock();

        const uint32 bytesPerPixel = ( BitPerPixel( texDesc.m_format ) + 7 ) / 8;
        uint32 mipLevel = 0;
        uint32 arrayIndex = 0;
        DecomposeSubresource( subresource, texDesc, mipLevel, arrayIndex );

        VkBufferImageCopy2 copyRegion = {
            .sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2,
            .bufferOffset = 0,
            .bufferRowLength = srcRowSize / bytesPerPixel,
            .bufferImageHeight = 0,
            .imageSubresource = {
                .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                .mipLevel = mipLevel,
                .baseArrayLayer = arrayIndex,
                .layerCount = 1
            },
            .imageOffset = offset,
            .imageExtent = extent,
        };

        VkCopyBufferToImageInfo2 copyInfo = {
            .sType = VK_STRUCTURE_TYPE_COPY_BUFFER_TO_IMAGE_INFO_2,
            .srcBuffer = intermediate->Resource(),
            .dstImage = vulkanImage,
            .dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            .regionCount = 1,
            .pRegions = &copyRegion,
        };

        vkCmdCopyBufferToImage2( m_cmdListResource.m_commandBuffer, &copyInfo );

        vkEndCommandBuffer( m_cmdListResource.m_commandBuffer );
    }

    bool VulkanUploadContext::IsFinished() const
    {
        return vkGetFenceStatus( VulkanDevice(), m_cmdListResource.m_fence ) == VK_SUCCESS;
    }

    VkCommandBuffer VulkanUploadContext::CommandBuffer() const
    {
        return m_cmdListResource.m_commandBuffer;
    }

    VkFence VulkanUploadContext::Fence() const
    {
        return m_cmdListResource.m_fence;
    }

    void VulkanResourceUploader::Prepare()
    {
        VulkanUploadContext* uploadContext = m_pendingListForUpload;
        while ( uploadContext != nullptr )
        {
            if ( uploadContext->IsFinished() )
            {
                VulkanUploadContext* deleteTarget = uploadContext;
                uploadContext = uploadContext->m_next;

                SLinkedList::Remove( m_pendingListForUpload, deleteTarget );

                std::destroy_at( deleteTarget );
                m_uploadContextPool.Deallocate( deleteTarget );
            }
            else
            {
                uploadContext = uploadContext->m_next;
            }
        }
    }

    void VulkanResourceUploader::Upload( VulkanBuffer& dest, const void* data, uint32 destOffset, uint32 numByte )
    {
        VulkanUploadContext& context = *m_uploadContextPool.Allocate();
        std::construct_at( &context );

        SLinkedList::AddToHead( m_pendingListForUpload, &context );
        context.Prepare();
        context.RecordUploadCommand( dest, data, destOffset, numByte );

        VkCommandBufferSubmitInfo commandBufferSubmitInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
            .commandBuffer = context.CommandBuffer(),
            .deviceMask = 0,
        };

        VkSubmitInfo2 submitInfo = {
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
            .commandBufferInfoCount = 1,
            .pCommandBufferInfos = &commandBufferSubmitInfo,
        };

        VkResult result = vkQueueSubmit2( VulkanTransferQueue(), 1, &submitInfo, context.Fence() );
        assert( result == VK_SUCCESS );
    }

    void VulkanResourceUploader::Upload( VulkanTexture& dest, const void* data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource )
    {
        VulkanUploadContext& context = *m_uploadContextPool.Allocate();
        std::construct_at( &context );

        SLinkedList::AddToHead( m_pendingListForUpload, &context );
        context.Prepare();
        context.RecordUploadCommand( dest, data, srcRowSize, pDestArea, subresource );

        VkCommandBufferSubmitInfo commandBufferSubmitInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
            .commandBuffer = context.CommandBuffer(),
            .deviceMask = 0,
        };

        VkSubmitInfo2 submitInfo = {
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
            .commandBufferInfoCount = 1,
            .pCommandBufferInfos = &commandBufferSubmitInfo,
        };

        VkResult result = vkQueueSubmit2( VulkanTransferQueue(), 1, &submitInfo, context.Fence() );
        assert( result == VK_SUCCESS );
    }
}
