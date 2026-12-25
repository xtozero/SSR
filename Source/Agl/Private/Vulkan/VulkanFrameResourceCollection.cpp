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

    void VulkanFrameResourceCollection::RegisterResource( const DeferredResource& resource )
    {
        m_deferredResources.emplace( resource );
    }

    void VulkanFrameResourceCollection::ReleaseResources()
    {
        m_resources.clear();
        for ( const auto& resource : m_deferredResources )
        {
            if ( resource.m_buffer != VK_NULL_HANDLE )
            {
                vkDestroyBuffer( VulkanDevice(), resource.m_buffer, nullptr );
            }

            if ( resource.m_memory != VK_NULL_HANDLE )
            {
                vkFreeMemory( VulkanDevice(), resource.m_memory, nullptr );
            }
        }

        ResetStackContainerScope resetResourceSet( m_resources, m_resourceAllocator );
        ResetStackContainerScope resetDeferredResourceSet( m_deferredResources, m_deferredResourceAllocator );

        m_resourceAllocator.Flush();
        m_deferredResourceAllocator.Flush();
    }

    VulkanFrameResourceCollection::VulkanFrameResourceCollection()
        : m_resources( m_resourceAllocator )
        , m_deferredResources( m_deferredResourceAllocator )
    {
    }
}
