#pragma once

#include <vulkan/vulkan.h>

namespace agl
{
    class VulkanImageDepthStencilView;
    class VulkanImageRenderTargetView;

    class VulkanPipelineCache final
    {
    public:
        void Prepare();

        void BindVertexBuffer( VkCommandBuffer commandBuffer, Buffer* const* vertexBuffers, uint32 startSlot, uint32 numBuffers, const uint32* strides, const uint32* offsets );
        void BindIndexBuffer( VkCommandBuffer commandBuffer, const Buffer* indexBuffer, uint32 indexOffset );

        void BindPipelineState( VkCommandBuffer commandBuffer, const GraphicsPipelineState* pipelineState );
        void BindPipelineState( VkCommandBuffer commandBuffer, const ComputePipelineState* pipelineState );

        void SetViewports( VkCommandBuffer commandBuffer, uint32 count, const CubeArea<float>* areas );
        void SetScissorRects( VkCommandBuffer commandBuffer, uint32 count, const RectangleArea<int32>* areas );
        void BeginRenderPass( const RasterOutputAttachments& attachments );

    private:
        void BindPipelineState( VkCommandBuffer commandBuffer, VkPipelineBindPoint bindPoint, VkPipeline newPipeline );

        // Vulkan guarantees at least 16 vertex input bindings (8 with VK_KHR_portability_subset).
        VkBuffer m_vertexBuffers[16] = {};
        VkDeviceSize m_vertexBufferOffsets[16] = {};
        VkDeviceSize m_vertexBufferSizes[16] = {};
        VkDeviceSize m_vertexBufferStrides[16] = {};
        uint32 m_numVertexBuffers = 0;

        VkBuffer m_indexBuffer = VK_NULL_HANDLE;
        uint32 m_indexBufferOffset = 0;

        VkPipeline m_graphicsPipeline = VK_NULL_HANDLE;
        VkPipeline m_computePipeline = VK_NULL_HANDLE;

        VkViewport m_viewports[MaxRendertagets] = {};
        uint32 m_numViewports = 0;

        VkRect2D m_scissorRects[MaxRendertagets] = {};
        uint32 m_numScissorRects = 0;

        VulkanImageRenderTargetView* m_rtvs[MaxRendertagets] = {};
        VulkanImageDepthStencilView* m_dsv = nullptr;
    };
}
