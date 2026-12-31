#pragma once

#include "StackMemoryAllocator.h"

#include <set>

namespace agl
{
    class VulkanFrameResourceCollection final
    {
        struct DeferredView
        {
            explicit DeferredView( const VkBufferView view ) noexcept
                : m_view( view ) {}

            explicit DeferredView( const VkImageView view ) noexcept
                : m_view( view )
                , m_isImage( true ) {}

            void* m_view = nullptr;
            bool m_isImage = false;

            friend bool operator<( const DeferredView& lhs, const DeferredView& rhs )
            {
                return lhs.m_view < rhs.m_view;
            }
        };

        struct DeferredResource
        {
            DeferredResource( const VkBuffer buffer, const VkDeviceMemory memory ) noexcept
                : m_resource( buffer )
                , m_memory( memory ) {}

            DeferredResource( const VkImage image, const VkDeviceMemory memory ) noexcept
                : m_resource( image )
                , m_isImage( true )
                , m_memory( memory ) {}

            void* m_resource = nullptr;
            bool m_isImage = false;
            VkDeviceMemory m_memory = VK_NULL_HANDLE;

            friend bool operator<( const DeferredResource& lhs, const DeferredResource& rhs )
            {
                return std::tie( lhs.m_resource, lhs.m_memory ) < std::tie( rhs.m_resource, rhs.m_memory );
            }
        };

    public:
        void RegisterResource( const GraphicsApiResource* resource );
        void RegisterResource( VkBufferView view );
        void RegisterResource( VkImageView view );
        void RegisterResource( VkBuffer buffer, VkDeviceMemory memory );
        void RegisterResource( VkImage image, VkDeviceMemory memory );

        void ReleaseResources();

        VulkanFrameResourceCollection();

    private:
        template <typename T>
        using StackSet = std::set<T, std::less<T>, StackAllocatorAdapter<T>>;

        using ResourceHandle = RefHandle<const GraphicsApiResource>;

        StackAllocator m_allocator;

        StackSet<ResourceHandle> m_resources;
        StackSet<DeferredView> m_deferredViews;
        StackSet<DeferredResource> m_deferredResources;
    };
}