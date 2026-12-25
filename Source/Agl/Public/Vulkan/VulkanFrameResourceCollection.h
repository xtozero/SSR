#pragma once

#include "StackMemoryAllocator.h"

#include <set>

namespace agl
{
    class VulkanFrameResourceCollection final
    {
        struct DeferredResource
        {
            VkBuffer m_buffer = VK_NULL_HANDLE;
            VkDeviceMemory m_memory = VK_NULL_HANDLE;

            friend bool operator<( const DeferredResource& lhs, const DeferredResource& rhs )
            {
                return std::tie( lhs.m_buffer, lhs.m_memory ) < std::tie( rhs.m_buffer, rhs.m_memory );
            }
        };

    public:
        void RegisterResource( const GraphicsApiResource* resource );
        void RegisterResource( const DeferredResource& resource );

        void ReleaseResources();

        VulkanFrameResourceCollection();

    private:
        using ResourceHandle = RefHandle<const GraphicsApiResource>;

        TypedStackAllocator<ResourceHandle> m_resourceAllocator;
        std::set<ResourceHandle, std::less<ResourceHandle>, TypedStackAllocator<ResourceHandle>> m_resources;

        TypedStackAllocator<DeferredResource> m_deferredResourceAllocator;
        std::set<DeferredResource, std::less<DeferredResource>, TypedStackAllocator<DeferredResource>> m_deferredResources;
    };
}