#pragma once

#include "GuideTypes.h"
#include "ICommandList.h"

#include <vulkan/vulkan.h>

namespace agl
{
    class VulkanCommandListResourcePool;
    class VulkanDescriptorSetAllocator;
    class VulkanFrameResourceCollection;
    class VulkanResourceUploader;

    Owner<IAgl*> CreateVulkanGraphicsApi();

    uint32 FindVulkanMemoryType( uint32 typeFilter, VkMemoryPropertyFlags properties );

    VkInstance VulkanInstance();
    VkPhysicalDevice VulkanPhysicalDevice();
    VkDevice VulkanDevice();

    VkQueue VulkanGraphicsQueue();
    VkQueue VulkanPresentQueue();
    VkQueue VulkanComputeQueue();
    VkQueue VulkanTransferQueue();

    VulkanCommandListResourcePool& VulkanCmdPool( CommandListType type );
    VulkanDescriptorSetAllocator& VulkanFrameDescriptorSetAllocator();
    VulkanFrameResourceCollection& VulkanFrameResources();
    VulkanResourceUploader& VulkanUploader();

    extern PFN_vkSetDebugUtilsObjectNameEXT vkSetDebugUtilsObjectNameEXT;
    void SetVulkanObjectDebugName( void* object, VkObjectType objectType, const char* name );
}
