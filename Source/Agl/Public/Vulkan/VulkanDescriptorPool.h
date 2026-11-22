#pragma once

#include "FixedBlockMemoryPool.h"

#include "SizedTypes.h"

#include <map>
#include <vector>
#include <vulkan/vulkan.h>

namespace agl
{
    class VulkanPipelineLayout;

    class VulkanDescriptorPool
    {
    public:
        VkDescriptorPool Resource() const
        {
            return m_descriptorPool;
        }

        void Reset();
        bool CanAllocateDescriptorSet( const VulkanPipelineLayout& piplineLayout ) const;

        VulkanDescriptorPool( VkDescriptorPool descriptorPool, uint32 maxDescriptorSet, const std::span<const VkDescriptorPoolSize>& maxDescriptors );
        VulkanDescriptorPool() = default;
        VulkanDescriptorPool( const VulkanDescriptorPool& ) = delete;
        VulkanDescriptorPool& operator=( const VulkanDescriptorPool& ) = delete;
        VulkanDescriptorPool( VulkanDescriptorPool&& other ) noexcept;
        VulkanDescriptorPool& operator=( VulkanDescriptorPool&& other ) noexcept;
        ~VulkanDescriptorPool();

    private:
        struct DescriptorCount
        {
            uint32 m_max = 0;
            uint32 m_remain = 0;
        };

        VkDescriptorPool m_descriptorPool = VK_NULL_HANDLE;
        uint32 m_maxDescriptorSet = 0;
        uint32 m_remainDescriptorSet = 0;
        std::map<VkDescriptorType, DescriptorCount> m_descriptorCounts;
    };

    struct VulkanDescriptorPoolBlock
    {
        VulkanDescriptorPool m_pool;
        VulkanDescriptorPoolBlock* m_next = nullptr;
    };

    struct AllocatedDescriptorSet
    {
        VulkanDescriptorPoolBlock* m_owner = nullptr;
        VkDescriptorSet m_descriptorSet;
    };

    class VulkanDescriptorSetAllocator
    {
    public:
        void Destroy();

        AllocatedDescriptorSet Alloc( const VulkanPipelineLayout& piplineLayout );

        void Reset() const;

    private:
        static constexpr uint32 DefaultMaxSets = 25000;
        static constexpr VkDescriptorPoolSize DefaultPoolSizes[] = {
            { VK_DESCRIPTOR_TYPE_SAMPLER, 256 },
            { VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 25000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 25000 },
            { VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 25000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, 25000 },
            { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 25000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 25000 },
            { VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, 25000 },
        };

        void AllocDescriptorPool();
        VulkanDescriptorPoolBlock* FindProperDescriptorPool( const VulkanPipelineLayout& piplineLayout ) const;

        VulkanDescriptorPoolBlock* m_descriptorPools = nullptr;

        FixedBlockMemoryPool<VulkanDescriptorPoolBlock> m_descriptorPoolBlocks;
    };
}
