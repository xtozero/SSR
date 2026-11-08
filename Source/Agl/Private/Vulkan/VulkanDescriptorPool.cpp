#include "VulkanDescriptorPool.h"

#include "VulkanApi.h"

namespace agl
{
    void VulkanDescriptorPool::Reset() const
    {
        vkResetDescriptorPool( VulkanDevice(), m_descriptorPool, 0 );
    }

    VulkanDescriptorPool::VulkanDescriptorPool( VkDescriptorPool descriptorPool, int32 maxDescriptorSet, const std::map<VkDescriptorType, uint32>& maxDescriptors )
        : m_descriptorPool( descriptorPool )
        , m_maxDescriptorSet( maxDescriptorSet )
        , m_maxDescriptors( maxDescriptors ) {}

    VulkanDescriptorPool::VulkanDescriptorPool( VulkanDescriptorPool&& other ) noexcept
    {
        *this = std::move( other );
    }

    VulkanDescriptorPool& VulkanDescriptorPool::operator=( VulkanDescriptorPool&& other ) noexcept
    {
        m_descriptorPool = other.m_descriptorPool;
        m_maxDescriptorSet = other.m_maxDescriptorSet;
        m_maxDescriptors = std::move( other.m_maxDescriptors );

        other.m_descriptorPool = VK_NULL_HANDLE;
        other.m_maxDescriptorSet = 0;

        return *this;
    }

    VulkanDescriptorPool::~VulkanDescriptorPool()
    {
        if ( m_descriptorPool != VK_NULL_HANDLE )
        {
            vkDestroyDescriptorPool( VulkanDevice(), m_descriptorPool, nullptr );
            m_descriptorPool = VK_NULL_HANDLE;
        }
    }

    void VulkanDescriptorSetAllocator::Reset() const
    {
        for ( VulkanDescriptorPoolBlock* block = m_descriptorPools; block != nullptr; block = m_descriptorPools->m_next )
        {
            block->m_pool.Reset();
        }
    }

    void VulkanDescriptorSetAllocator::AllocDescriptorPool()
    {
        VulkanDescriptorPoolBlock* newBlock = m_descriptorPoolBlocks.Allocate();

        VkDescriptorPool descriptorPool = VK_NULL_HANDLE;

        VkDescriptorPoolCreateInfo descriptorPoolCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
            .maxSets = DefaultMaxSets,
            .poolSizeCount = std::extent_v<decltype( DefaultPoolSizes )>,
            .pPoolSizes = DefaultPoolSizes,
        };

        vkCreateDescriptorPool( VulkanDevice(), &descriptorPoolCreateInfo, nullptr, &descriptorPool );
    }
}
