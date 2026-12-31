#include "VulkanFrameResourceCollection.h"

namespace agl
{
    void VulkanFrameResourceCollection::RegisterResource( const GraphicsApiResource* resource )
    {
        if ( resource == nullptr )
        {
            return;
        }

        m_resources.emplace( resource );
    }

    void VulkanFrameResourceCollection::RegisterResource( VkBufferView view )
    {
        m_deferredViews.emplace( view );
    }

    void VulkanFrameResourceCollection::RegisterResource( VkImageView view )
    {
        m_deferredViews.emplace( view );
    }

    void VulkanFrameResourceCollection::RegisterResource( VkBuffer buffer, VkDeviceMemory memory )
    {
        m_deferredResources.emplace( buffer, memory );
    }

    void VulkanFrameResourceCollection::RegisterResource( VkImage image, VkDeviceMemory memory )
    {
        m_deferredResources.emplace( image, memory );
    }

    void VulkanFrameResourceCollection::ReleaseResources()
    {
        m_resources.clear();
        for ( const auto& view : m_deferredViews )
        {
            if ( view.m_view != nullptr )
            {
                if ( view.m_isImage )
                {
                    vkDestroyImageView( VulkanDevice(), static_cast<VkImageView>( view.m_view ), nullptr );
                }
                else
                {
                    vkDestroyBufferView( VulkanDevice(), static_cast<VkBufferView>( view.m_view ), nullptr );
                }
            }
        }

        for ( const auto& resource : m_deferredResources )
        {
            if ( resource.m_resource != nullptr )
            {
                if ( resource.m_isImage )
                {
                    vkDestroyImage( VulkanDevice(), static_cast<VkImage>( resource.m_resource ), nullptr );
                }
                else
                {
                    vkDestroyBuffer( VulkanDevice(), static_cast<VkBuffer>( resource.m_resource ), nullptr );
                }
            }

            if ( resource.m_memory != VK_NULL_HANDLE )
            {
                vkFreeMemory( VulkanDevice(), resource.m_memory, nullptr );
            }
        }

        ResetStackContainerScope resetResourceSet( m_resources, m_allocator );
        ResetStackContainerScope resetDeferredViewSet( m_deferredViews, m_allocator );
        ResetStackContainerScope resetDeferredResourceSet( m_deferredResources, m_allocator );

        m_allocator.Purge();
    }

    VulkanFrameResourceCollection::VulkanFrameResourceCollection()
        : m_resources( m_allocator )
        , m_deferredViews( m_allocator )
        , m_deferredResources( m_allocator )
    {
    }
}
