#pragma once

#include "FixedBlockMemoryPool.h"

#include "SizedTypes.h"

#include <map>
#include <vector>
#include <vulkan/vulkan.h>

namespace agl
{
    class VulkanDescriptorPool
    {
    public:
        VkDescriptorPool Resource() const
        {
            return m_descriptorPool;
        }

        void Reset() const;

        VulkanDescriptorPool( VkDescriptorPool descriptorPool, int32 maxDescriptorSet, const std::map<VkDescriptorType, uint32>& maxDescriptors );
        VulkanDescriptorPool() = default;
        VulkanDescriptorPool( const VulkanDescriptorPool& ) = delete;
        VulkanDescriptorPool& operator=( const VulkanDescriptorPool& ) = delete;
        VulkanDescriptorPool( VulkanDescriptorPool&& other ) noexcept;
        VulkanDescriptorPool& operator=( VulkanDescriptorPool&& other ) noexcept;
        ~VulkanDescriptorPool();

    private:
        VkDescriptorPool m_descriptorPool = VK_NULL_HANDLE;
        int32 m_maxDescriptorSet = 0;
        std::map<VkDescriptorType, uint32> m_maxDescriptors;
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
        AllocatedDescriptorSet Alloc();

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

        VulkanDescriptorPoolBlock* m_descriptorPools = nullptr;

        FixedBlockMemoryPool<VulkanDescriptorPoolBlock> m_descriptorPoolBlocks;
    };
}
