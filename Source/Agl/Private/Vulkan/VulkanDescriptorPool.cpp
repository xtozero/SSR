#include "VulkanDescriptorPool.h"

#include "SingleLInkedList.h"
#include "VulkanApi.h"

namespace agl
{
    void VulkanDescriptorPool::Reset()
    {
        vkResetDescriptorPool( VulkanDevice(), m_descriptorPool, 0 );

        m_remainDescriptorSet = m_maxDescriptorSet;
        for ( DescriptorCount& count : m_descriptorCounts | std::views::values )
        {
            count.m_remain = count.m_max;
        }
    }

    bool VulkanDescriptorPool::CanAllocateDescriptorSet( const VulkanPipelineLayout& piplineLayout ) const
    {
        const auto& requiredCounts = piplineLayout.GetRequiredDescriptorCounts();

        for ( const VkDescriptorPoolSize& count : requiredCounts )
        {
            auto found = m_descriptorCounts.find( count.type );
            if ( ( found == std::end( m_descriptorCounts ) )
                || ( found->second.m_remain < count.descriptorCount ) )
            {
                return false;
            }
        }

        return true;
    }

    VulkanDescriptorPool::VulkanDescriptorPool( VkDescriptorPool descriptorPool, uint32 maxDescriptorSet, const std::span<const VkDescriptorPoolSize>& maxDescriptors )
        : m_descriptorPool( descriptorPool )
        , m_maxDescriptorSet( maxDescriptorSet )
    {
        for ( const auto& [descriptorType, maxSize] : maxDescriptors )
        {
            m_descriptorCounts.emplace( descriptorType, DescriptorCount{ maxSize, 0 } );
        }
    }

    VulkanDescriptorPool::VulkanDescriptorPool( VulkanDescriptorPool&& other ) noexcept
    {
        *this = std::move( other );
    }

    VulkanDescriptorPool& VulkanDescriptorPool::operator=( VulkanDescriptorPool&& other ) noexcept
    {
        m_descriptorPool = other.m_descriptorPool;
        m_maxDescriptorSet = other.m_maxDescriptorSet;
        m_descriptorCounts = std::move( other.m_descriptorCounts );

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

    void VulkanDescriptorSetAllocator::Destroy()
    {
        for ( VulkanDescriptorPoolBlock* block = m_descriptorPools; block != nullptr; )
        {
            VulkanDescriptorPoolBlock* temp = block;
            block = block->m_next;

            std::destroy_at( &temp->m_pool );
            m_descriptorPoolBlocks.Deallocate( temp );
        }
    }

    AllocatedDescriptorSet VulkanDescriptorSetAllocator::Alloc( const VulkanPipelineLayout& piplineLayout )
    {
        VulkanDescriptorPoolBlock* block = FindProperDescriptorPool( piplineLayout );
        if ( block == nullptr )
        {
            AllocDescriptorPool();
            block = m_descriptorPools;
        }

        AllocatedDescriptorSet allocatedDescriptorSet = {
            .m_owner = block,
        };

        VkDescriptorSetLayout setLayout = piplineLayout.GetDescriptorSetLayout();

        VkDescriptorSetAllocateInfo descriptorSetAllocateInfo = {
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
            .descriptorPool = block->m_pool.Resource(),
            .descriptorSetCount = 1,
            .pSetLayouts = &setLayout,
        };

        vkAllocateDescriptorSets( VulkanDevice(), &descriptorSetAllocateInfo, &allocatedDescriptorSet.m_descriptorSet );

        return allocatedDescriptorSet;
    }

    void VulkanDescriptorSetAllocator::Reset() const
    {
        for ( VulkanDescriptorPoolBlock* block = m_descriptorPools; block != nullptr; block = block->m_next )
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

        std::construct_at( &newBlock->m_pool
            , descriptorPool
            , descriptorPoolCreateInfo.maxSets
            , std::span( descriptorPoolCreateInfo.pPoolSizes, descriptorPoolCreateInfo.poolSizeCount ) );

        SLinkedList::AddToHead( m_descriptorPools, newBlock );
    }

    VulkanDescriptorPoolBlock* VulkanDescriptorSetAllocator::FindProperDescriptorPool( const VulkanPipelineLayout& piplineLayout ) const
    {
        for ( VulkanDescriptorPoolBlock* block = m_descriptorPools; block != nullptr; block = block->m_next )
        {
            if ( block->m_pool.CanAllocateDescriptorSet( piplineLayout ) )
            {
                return block;
            }
        }

        return nullptr;
    }
}
