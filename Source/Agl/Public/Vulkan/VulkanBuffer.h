#pragma once

#include <vulkan/vulkan.h>

#include "Buffer.h"

namespace agl
{
    class VulkanBufferView;

    class VulkanBuffer : public Buffer
    {
    public:
        virtual void CreateShaderResource() override;
        virtual void CreateUnorderedAccess() override;

        virtual void* Resource() const override;

        virtual LockedResource Lock( ResourceLockFlag lockFlag = ResourceLockFlag::WriteDiscard );
        virtual void UnLock();

        VkBuffer Resource();

        VulkanBuffer( const BufferDesc& desc, const char* debugName, ResourceState initialState, const void* initData );
        virtual ~VulkanBuffer() override;
        VulkanBuffer( const VulkanBuffer& ) = delete;
        VulkanBuffer& operator=( const VulkanBuffer& ) = delete;
        VulkanBuffer( VulkanBuffer&& ) = delete;
        VulkanBuffer& operator=( VulkanBuffer&& ) = delete;

    protected:
        virtual void SetDebugObjectName() override;
        virtual void CreateBuffer();
        virtual void DestroyBuffer();

        uint8* m_dataStorage = nullptr;
        bool m_hasInitData = false;

        bool m_neverLocked = true;

    private:
        virtual void InitResource() override;
        virtual void FreeResource() override;

        void CreateView();

        VkBuffer m_buffer = VK_NULL_HANDLE;
        VkDeviceMemory m_deviceMemory = VK_NULL_HANDLE;

        RefHandle<VulkanBufferView> m_view;
    };
}
