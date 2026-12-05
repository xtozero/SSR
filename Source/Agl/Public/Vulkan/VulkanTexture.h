#pragma once

#include "Texture.h"

namespace agl
{
    struct VulkanTextureInitData
    {
        const void* m_data = nullptr;
        uint64 m_pitch = 0;
        uint64 m_slicePitch = 0;
    };

    class VulkanTexture : public TextureBase
    {
    public:
        virtual void* Resource() const override;

        virtual void CreateShaderResource( std::optional<ResourceFormat> overrideFormat = {} ) override;
        virtual void CreateUnorderedAccess( std::optional<ResourceFormat> overrideFormat = {} ) override;

        virtual LockedResource Lock( uint32 subResource = 0 );
        virtual void UnLock( uint32 subResource = 0 );

        VulkanTexture( const TextureDesc& desc, const char* debugName, ResourceState initialState, const ResourceInitData* initData );
        VulkanTexture() = default;
        VulkanTexture( const VulkanTexture& ) = delete;
        VulkanTexture& operator=( const VulkanTexture& ) = delete;
        VulkanTexture( VulkanTexture&& ) = delete;
        VulkanTexture& operator=( VulkanTexture&& ) = delete;

    protected:
        virtual void CreateTexture() override;

        VkImage m_image = VK_NULL_HANDLE;
        VkDeviceMemory m_deviceMemory = VK_NULL_HANDLE;

        bool m_isExternalImage = false;

    private:
        virtual void InitResource() override;
        virtual void FreeResource() override;

        void SetInitData( const ResourceInitData& initData );

        std::vector<VulkanTextureInitData> m_initData;
    };

    class VulkanTexture2D : public VulkanTexture
    {
    public:
        virtual void CreateRenderTarget( std::optional<ResourceFormat> overrideFormat = {} ) override;
        virtual void CreateDepthStencil( std::optional<ResourceFormat> overrideFormat = {} ) override;

        VulkanTexture2D( const TextureDesc& desc, const char* debugName, ResourceState initialState, const ResourceInitData* initData );
        VulkanTexture2D( VkImage image, const char* debugName, const TextureDesc& desc );
    };

    class VulkanTexture3D : public VulkanTexture
    {
    public:
        virtual void CreateRenderTarget( std::optional<ResourceFormat> overrideFormat = {} ) override;
        virtual void CreateDepthStencil( std::optional<ResourceFormat> overrideFormat = {} ) override {}

        VulkanTexture3D( const TextureDesc& desc, const char* debugName, ResourceState initialState, const ResourceInitData* initData );
    };
}
