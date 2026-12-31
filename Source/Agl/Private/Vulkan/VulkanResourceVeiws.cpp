#include "VulkanResourceVeiws.h"

namespace agl
{
    void VulkanImageShaderResourceView::UpdateTextureMips()
    {
        CreateImageView();
    }

    VulkanImageRenderTargetView::VulkanImageRenderTargetView( const VulkanTexture& owner, const ColorF& clearColor ) noexcept
        : BaseClass( owner )
        , m_clearColor( clearColor )
    {}

    ColorF VulkanImageRenderTargetView::GetClearColor() const
    {
        return m_clearColor;
    }

    VulkanImageDepthStencilView::VulkanImageDepthStencilView( const VulkanTexture& owner, float depthValue, uint8 stencilValue ) noexcept
        : BaseClass( owner )
        , m_depthClearValue( depthValue )
        , m_stencilClearValue( stencilValue )
    {
    }

    float VulkanImageDepthStencilView::GetDepthClearValue() const
    {
        return m_depthClearValue;
    }

    uint8 VulkanImageDepthStencilView::GetStencilClearValue() const
    {
        return m_stencilClearValue;
    }

    void VulkanBufferView::InitResource()
    {
        VkBufferViewCreateInfo createInfo = {
            .sType = VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO,
            .buffer = static_cast<VkBuffer>( m_owner->Resource() ),
            .format = VulkanFlagConverter::ConvertToFormat( m_owner->GetDesc().m_format ),
            .offset = 0,
            .range = VK_WHOLE_SIZE,
        };

        VkResult result = vkCreateBufferView( VulkanDevice(), &createInfo, nullptr, &m_view );
        assert( result == VK_SUCCESS );
    }

    void VulkanBufferView::FreeResource()
    {
        if ( m_view != VK_NULL_HANDLE )
        {
            vkDestroyBufferView( VulkanDevice(), m_view, nullptr );
            m_view = VK_NULL_HANDLE;
        }
    }
}
