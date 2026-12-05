#include "VulkanPipelineCache.h"

#include "VulkanPipelineState.h"
#include "VulkanResourceManager.h"

namespace agl
{
    void VulkanPipelineCache::Prepare()
    {
        std::memset( m_vertexBuffers, 0, sizeof( m_vertexBuffers ) );
        std::memset( m_vertexBufferOffsets, 0, sizeof( m_vertexBufferOffsets ) );
        std::memset( m_vertexBufferSizes, 0, sizeof( m_vertexBufferSizes ) );
        std::memset( m_vertexBufferStrides, 0, sizeof( m_vertexBufferStrides ) );
        m_numVertexBuffers = 0;

        m_indexBuffer = VK_NULL_HANDLE;
        m_indexBufferOffset = 0;

        m_graphicsPipeline = VK_NULL_HANDLE;
        m_computePipeline = VK_NULL_HANDLE;

        std::memset( m_viewports, 0, sizeof( m_viewports ) );
        m_numViewports = 0;

        std::memset( m_scissorRects, 0, sizeof( m_scissorRects ) );
        m_numScissorRects = 0;

        std::memset( m_rtvs, 0, sizeof( m_rtvs ) );
        m_dsv = nullptr;
    }

    void VulkanPipelineCache::BindVertexBuffer( VkCommandBuffer commandBuffer, Buffer* const* vertexBuffers, uint32 startSlot, uint32 numBuffers, const uint32* strides, const uint32* offsets )
    {
        if ( numBuffers == 0 )
        {
            return;
        }

        assert( numBuffers <= 16 );

        VkBuffer vkBuffers[16] = {};
        VkDeviceSize vkOffsets[16] = {};
        VkDeviceSize vkSizes[16] = {};
        VkDeviceSize vkStrides[16] = {};

        for ( uint32 i = 0; i < numBuffers; ++i )
        {
            auto vulkanBuffer = static_cast<VulkanBuffer*>( vertexBuffers[i] );
            vkBuffers[i] = vulkanBuffer->Resource();
            vkOffsets[i] = offsets[i];
            vkSizes[i] = vulkanBuffer->Size() - offsets[i];
            vkStrides[i] = strides[i];
        }

        if ( m_numVertexBuffers == numBuffers )
        {
            bool alreadyBound = (std::memcmp( vkBuffers, m_vertexBuffers, sizeof( VkBuffer ) * numBuffers ) == 0)
                    && (std::memcmp( vkOffsets, m_vertexBufferOffsets, sizeof( VkDeviceSize ) * numBuffers ) == 0)
                    && (std::memcmp( vkSizes, m_vertexBufferSizes, sizeof( VkDeviceSize ) * numBuffers ) == 0)
                    && (std::memcmp( vkStrides, m_vertexBufferStrides, sizeof( VkDeviceSize ) * numBuffers ) == 0);

            if ( alreadyBound )
            {
                return;
            }
        }

        if ( vertexBuffers != nullptr )
        {
            for ( uint32 i = 0; i < numBuffers; ++i )
            {
                VulkanFrameResources().RegisterResource( vertexBuffers[i] );
            }
        }

        std::copy( std::begin( vkBuffers ), std::end( vkBuffers ), std::begin( m_vertexBuffers ) );
        std::copy( std::begin( vkOffsets ), std::end( vkOffsets ), std::begin( m_vertexBufferOffsets ) );
        std::copy( std::begin( vkSizes ), std::end( vkSizes ), std::begin( m_vertexBufferSizes ) );
        std::copy( std::begin( vkStrides ), std::end( vkStrides ), std::begin( m_vertexBufferStrides ) );
        m_numVertexBuffers = numBuffers;

        // Use vkCmdBindVertexBuffers2 if dynamic vertex strides are required.
        // vkCmdBindVertexBuffers2( commandBuffer, startSlot, numBuffers, vkBuffers, vkOffsets, vkSizes, vkStrides );
        vkCmdBindVertexBuffers( commandBuffer, startSlot, numBuffers, vkBuffers, vkOffsets );
    }

    void VulkanPipelineCache::BindIndexBuffer( VkCommandBuffer commandBuffer, const Buffer* indexBuffer, uint32 indexOffset )
    {
        if ( indexBuffer == nullptr )
        {
            return;
        }

        VkBuffer buffer = static_cast<VkBuffer>( indexBuffer->Resource() );
        if ( buffer == m_indexBuffer && m_indexBufferOffset == indexOffset )
        {
            return;
        }

        VulkanFrameResources().RegisterResource( indexBuffer );

        m_indexBuffer = buffer;
        m_indexBufferOffset = indexOffset;

        VkIndexType indexType = indexBuffer->Stride() > sizeof( uint16 ) ? VK_INDEX_TYPE_UINT32 : VK_INDEX_TYPE_UINT16;
        vkCmdBindIndexBuffer2( commandBuffer, buffer, indexOffset, VK_WHOLE_SIZE, indexType );
    }

    void VulkanPipelineCache::BindPipelineState( VkCommandBuffer commandBuffer, const GraphicsPipelineState* pipelineState )
    {
        auto vulkanPipelineState = static_cast<const VulkanGraphicsPipelineState*>( pipelineState );
        if ( vulkanPipelineState == nullptr )
        {
            return;
        }

        VkFormat rtvFormats[MaxRendertagets] = {};
        size_t numRTV = 0;
        for ( uint32 i = 0; i < MaxRendertagets; ++i )
        {
            if ( auto rtv = m_rtvs[i] )
            {
                rtvFormats[i] = rtv->GetFormat();
                numRTV = i + 1;
            }
        }
        VkFormat dsvFormat = m_dsv ? m_dsv->GetFormat() : VK_FORMAT_UNDEFINED;

        auto& vulkanResourceManager = *static_cast<VulkanResourceManager*>( GetInterface<IResourceManager>() );
        VkPipeline vulkanPipeline = vulkanResourceManager.FindOrCreate( vulkanPipelineState, { rtvFormats, numRTV }, dsvFormat );

        BindPipelineState( commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, vulkanPipeline );
    }

    void VulkanPipelineCache::BindPipelineState( VkCommandBuffer commandBuffer, const ComputePipelineState* pipelineState )
    {
        auto vulkanPipelineState = static_cast<const VulkanComputePipelineState*>( pipelineState );
        if ( vulkanPipelineState == nullptr )
        {
            return;
        }

        auto& vulkanResourceManager = *static_cast<VulkanResourceManager*>( GetInterface<IResourceManager>() );
        VkPipeline vulkanPipeline = vulkanResourceManager.FindOrCreate( vulkanPipelineState );

        BindPipelineState( commandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, vulkanPipeline );
    }

    void VulkanPipelineCache::SetViewports( VkCommandBuffer commandBuffer, uint32 count, const CubeArea<float>* areas )
    {
        VkViewport viewports[MaxRendertagets] = {};
        static_assert( sizeof( viewports ) == sizeof( m_viewports ) );

        for ( uint32 i = 0; i < count; ++i )
        {
            // Flip the viewport Y-axis to match D3D12 coordinate conventions.
            float height = areas[i].m_bottom - areas[i].m_top;

            viewports[i] = {
                .x = areas[i].m_left,
                .y = areas[i].m_bottom,
                .width = areas[i].m_right - areas[i].m_left,
                .height = -height,
                .minDepth = areas[i].m_front,
                .maxDepth = areas[i].m_back
            };
        }

        auto pred = []( const VkViewport& lhs, const VkViewport& rhs )
        {
            return lhs.x == rhs.x
                && lhs.y == rhs.y
                && lhs.width == rhs.width
                && lhs.height == rhs.height
                && lhs.minDepth == rhs.minDepth
                && lhs.maxDepth == rhs.maxDepth;
        };

        if ( std::equal( std::begin( viewports ), std::end( viewports ), std::begin( m_viewports ), pred ) )
        {
            return;
        }

        std::ranges::copy( viewports, std::begin( m_viewports ) );
        m_numViewports = count;

        vkCmdSetViewportWithCount( commandBuffer, count, viewports );
    }

    void VulkanPipelineCache::SetScissorRects( VkCommandBuffer commandBuffer, uint32 count, const RectangleArea<int32>* areas )
    {
        VkRect2D scissorRects[MaxRendertagets] = {};
        static_assert( sizeof( scissorRects ) == sizeof( m_scissorRects ) );

        for ( uint32 i = 0; i < count; ++i )
        {
            scissorRects[i] = {
                .offset = {
                    .x = areas[i].m_left,
                    .y = areas[i].m_top,
                },
                .extent = {
                    .width = static_cast<uint32>( areas[i].m_right - areas[i].m_left ),
                    .height = static_cast<uint32>( areas[i].m_bottom - areas[i].m_top ),
                }
            };
        }

        auto pred = []( const VkRect2D& lhs, const VkRect2D& rhs )
        {
            return lhs.offset.x == rhs.offset.x
                && lhs.offset.y == rhs.offset.y
                && lhs.extent.width == rhs.extent.width
                && lhs.extent.height == rhs.extent.height;
        };

        if ( std::equal( std::begin( scissorRects ), std::end( scissorRects ), std::begin( m_scissorRects ), pred ) )
        {
            return;
        }

        std::ranges::copy( scissorRects, std::begin( m_scissorRects ) );
        m_numScissorRects = count;

        vkCmdSetScissorWithCount( commandBuffer, count, scissorRects );
    }

    void VulkanPipelineCache::BeginRenderPass( const RasterOutputAttachments& attachments )
    {
        std::memset( m_rtvs, 0, sizeof( m_rtvs ) );
        for ( size_t i = 0; i < attachments.m_rtAttachments.size(); ++i )
        {
            m_rtvs[i] = static_cast<VulkanImageRenderTargetView*>( attachments.m_rtAttachments[i].m_view );
        }
        m_dsv = static_cast<VulkanImageDepthStencilView*>( attachments.m_dsAttachment.m_view );
    }

    void VulkanPipelineCache::BindPipelineState( VkCommandBuffer commandBuffer, VkPipelineBindPoint bindPoint, VkPipeline newPipeline )
    {
        if ( newPipeline == VK_NULL_HANDLE )
        {
            return;
        }

        VkPipeline* cachedPipeline = nullptr;
        if ( bindPoint == VK_PIPELINE_BIND_POINT_GRAPHICS )
        {
            cachedPipeline = &m_graphicsPipeline;
        }
        else if ( bindPoint == VK_PIPELINE_BIND_POINT_COMPUTE )
        {
            cachedPipeline = &m_computePipeline;
        }

        if ( ( cachedPipeline == nullptr )
            || ( *cachedPipeline == newPipeline ) )
        {
            return;
        }

        *cachedPipeline = newPipeline;
        vkCmdBindPipeline( commandBuffer, bindPoint, newPipeline );
    }
}
