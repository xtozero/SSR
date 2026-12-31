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

    void VulkanUploadContext::RecordUploadCommand( VulkanBuffer& dest, const std::span<const uint8>& data, uint32 destOffset, uint32 numByte )
    {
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
        m_intermediateResources.emplace_back( intermediateResource );

        auto intermediate = RefStaticCast<VulkanBuffer>( intermediateResource );
        void* mappedData = intermediate->Lock().m_data;

        std::memcpy( mappedData, data.data(), numByte );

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
    }

    void VulkanUploadContext::RecordUploadCommand( VulkanTexture& dest, const std::span<const uint8>& data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource )
    {
        const TextureDesc& texDesc = dest.GetDesc();

        uint32 mipLevel = 0;
        uint32 arrayIndex = 0;
        DecomposeSubresource( subresource, texDesc, mipLevel, arrayIndex );

        VkOffset3D offset = {
            .x =0,
            .y = 0,
            .z = 0,
        };

        VkExtent3D extent = {
            .width = std::max<uint32>( texDesc.m_width >> mipLevel, 1 ),
            .height = std::max<uint32>( texDesc.m_height >> mipLevel, 1 ),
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

        auto numByte = static_cast<uint32>( data.size_bytes() );

        BufferDesc desc = {
            .m_stride = numByte,
            .m_count = 1,
            .m_access = ResourceAccess::Upload,
            .m_bindType = ResourceBindType::CopySource,
            .m_miscFlag = ResourceMisc::Intermediate,
            .m_format = ResourceFormat::Unknown
        };

        auto intermediateResource = Buffer::Create( desc, "Uploader.Buffer.Intermediate" );
        m_intermediateResources.emplace_back( intermediateResource );

        auto intermediate = RefStaticCast<VulkanBuffer>( intermediateResource );
        void* mappedData = intermediate->Lock().m_data;

        std::memcpy( mappedData, data.data(), numByte );

        intermediate->UnLock();

        const uint32 bytesPerPixel = ( BitPerPixel( texDesc.m_format ) + 7 ) / 8;

        VkBufferImageCopy2 copyRegion = {
            .sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2,
            .bufferOffset = 0,
            .bufferRowLength = 0, // TODO: srcRowSize / bytesPerPixel,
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
            .dstImage = static_cast<VkImage>( dest.Resource() ),
            .dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            .regionCount = 1,
            .pRegions = &copyRegion,
        };

        vkCmdCopyBufferToImage2( m_cmdListResource.m_commandBuffer, &copyInfo );
    }

    bool VulkanUploadContext::IsFinished() const
    {
        return vkGetFenceStatus( VulkanDevice(), m_cmdListResource.m_fence ) == VK_SUCCESS;
    }

    void VulkanUploadContext::OnUploadFinished() const
    {
        if ( m_initialState != ResourceState::Common )
        {
            ResourceTransition transition = {
                .m_pResource = m_destResource->Resource(),
                .m_pTransitionable = m_destResource.Get(),
                .m_subResource = 0,
                .m_state = m_initialState,
                .m_isBuffer = m_destResource->IsBuffer(),
            };

            ICommandList* commandList = GetInterface<IAgl>()->GetCommandList();
            commandList->AddTransition( transition );
        }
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
                uploadContext->OnUploadFinished();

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

    void VulkanResourceUploader::Begin( VulkanBuffer& dest, ResourceState initialState )
    {
        assert( m_curUploadContext == nullptr );

        AcquireUploadContext( dest, initialState );
    }

    void VulkanResourceUploader::Begin( VulkanTexture& dest, ResourceState initialState )
    {
        assert( m_curUploadContext == nullptr );

        AcquireUploadContext( dest, initialState );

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

            vkCmdPipelineBarrier2( m_curUploadContext->m_cmdListResource.m_commandBuffer, &dependencyInfo );

            dest.SetResourceState( ResourceState::CopyDest );
        }
    }

    void VulkanResourceUploader::End()
    {
        assert( m_curUploadContext != nullptr );

        vkEndCommandBuffer( m_curUploadContext->CommandBuffer() );

        VkCommandBufferSubmitInfo commandBufferSubmitInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
            .commandBuffer = m_curUploadContext->CommandBuffer(),
            .deviceMask = 0,
        };

        VkSubmitInfo2 submitInfo = {
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
            .commandBufferInfoCount = 1,
            .pCommandBufferInfos = &commandBufferSubmitInfo,
        };

        VkResult result = vkQueueSubmit2( VulkanTransferQueue(), 1, &submitInfo, m_curUploadContext->Fence() );
        assert( result == VK_SUCCESS );

        m_curUploadContext = nullptr;
    }

    void VulkanResourceUploader::UploadBuffer( const std::span<const uint8>& data, uint32 destOffset, uint32 numByte ) const
    {
        assert( m_curUploadContext != nullptr );
        assert( m_curUploadContext->m_destResource->IsBuffer() );

        auto dest = RefStaticCast<VulkanBuffer>( m_curUploadContext->m_destResource );
        m_curUploadContext->RecordUploadCommand( *dest.Get(), data, destOffset, numByte );
    }

    void VulkanResourceUploader::UploadTexture( const std::span<const uint8>& data, uint32 srcRowSize, const CubeArea<uint32>* pDestArea, uint32 subresource ) const
    {
        assert( m_curUploadContext != nullptr );
        assert( m_curUploadContext->m_destResource->IsTexture() );

        auto dest = RefStaticCast<VulkanTexture>( m_curUploadContext->m_destResource );
        m_curUploadContext->RecordUploadCommand( *dest.Get(), data, srcRowSize, pDestArea, subresource );
    }

    void VulkanResourceUploader::AcquireUploadContext( GpuResource& dest, ResourceState initialState )
    {
        VulkanUploadContext& context = *m_uploadContextPool.Allocate();
        std::construct_at( &context );
        context.m_destResource = &dest;
        context.m_initialState = initialState;

        SLinkedList::AddToHead( m_pendingListForUpload, &context );
        context.Prepare();

        m_curUploadContext = &context;
    }
}
