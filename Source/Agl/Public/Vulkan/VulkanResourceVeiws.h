#pragma once

#include "VulkanApi.h"
#include "VulkanFlagConverter.h"
#include "VulkanTexture.h"

namespace agl
{
    class VulkanBuffer;
    class VulkanTexture;

    template <typename BaseClass>
    class VulkanImageViewBase : public BaseClass
    {
    public:
        VkImageView GetImageView() const { return m_view; }
        VkFormat GetFormat() const { return m_format; }

        explicit VulkanImageViewBase( const VulkanTexture& owner, uint32 mipSlice = 0 ) noexcept
            : BaseClass( owner )
            , m_mipSlice( mipSlice )
        {
            m_format = VulkanFlagConverter::ConvertToFormat( owner.GetDesc().m_format );
        }

        VulkanImageViewBase( const VulkanImageViewBase& other )
        {
            *this = other;
        }

        VulkanImageViewBase& operator=( const VulkanImageViewBase& other )
        {
            BaseClass::operator=( other );

            if ( this != &other )
            {
                m_view = other.m_view;
            }

            return *this;
        }

        VulkanImageViewBase( VulkanImageViewBase&& other ) noexcept
        {
            *this = std::move( other );
        }

        VulkanImageViewBase& operator=( VulkanImageViewBase&& other ) noexcept
        {
            BaseClass::operator=( std::move( other ) );

            if ( this != &other )
            {
                m_view = other.m_view;

                other.m_view = VK_NULL_HANDLE;
            }

            return *this;
        }

    protected:
        void CreateImageView()
        {
            auto vulkanTexture = static_cast<const VulkanTexture*>( this->GetOwner() );
            const TextureDesc& desc = vulkanTexture->GetDesc();

            VkImageViewType viewType = VK_IMAGE_VIEW_TYPE_3D;
            bool isTexture2D = IsTexture2D( desc );
            constexpr bool isRTV = std::is_same_v<BaseClass, RenderTargetView>;
            constexpr bool isUAV = std::is_same_v<BaseClass, UnorderedAccessView>;
            if ( isTexture2D || isRTV )
            {
                if ( HasAnyFlags( desc.m_miscFlag, ResourceMisc::TextureCube ) )
                {
                    if constexpr ( isUAV )
                    {
                        viewType = VK_IMAGE_VIEW_TYPE_2D_ARRAY;
                    }
                    else
                    {
                        viewType = ( desc.m_depth == 6 ) ? VK_IMAGE_VIEW_TYPE_CUBE : VK_IMAGE_VIEW_TYPE_CUBE_ARRAY;
                    }
                }
                else
                {
                    viewType = ( desc.m_depth == 1 ) ? VK_IMAGE_VIEW_TYPE_2D : VK_IMAGE_VIEW_TYPE_2D_ARRAY;
                }
            }

            VkImageAspectFlags aspectMask = HasAnyFlags( desc.m_bindType, ResourceBindType::DepthStencil )
                                                ? (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT)
                                                : VK_IMAGE_ASPECT_COLOR_BIT;

            VkImageViewCreateInfo imageViewCreateInfo = {
                .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
                .image = static_cast<VkImage>( vulkanTexture->Resource() ),
                .viewType = viewType,
                .format = m_format,
                .components = {
                    .r = VK_COMPONENT_SWIZZLE_IDENTITY,
                    .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                    .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                    .a = VK_COMPONENT_SWIZZLE_IDENTITY,
                },
                .subresourceRange = {
                    .aspectMask = aspectMask,
                    .baseMipLevel = m_mipSlice,
                    .levelCount = isUAV ? 1 : desc.m_mipLevels,
                    .baseArrayLayer = 0,
                    .layerCount = ( isTexture2D || isRTV ) ? desc.m_depth : 1,
                }
            };

            VkResult result = vkCreateImageView( VulkanDevice(), &imageViewCreateInfo, nullptr, &m_view );
            assert( result == VK_SUCCESS );
        }

        VkImageView m_view = VK_NULL_HANDLE;

    private:
        virtual void InitResource() override
        {
            CreateImageView();
        }

        virtual void FreeResource() override
        {
            BaseClass::FreeResource();

            if ( m_view != VK_NULL_HANDLE )
            {
                vkDestroyImageView( VulkanDevice(), m_view, nullptr );
                m_view = VK_NULL_HANDLE;
            }
        }

        VkFormat m_format = VK_FORMAT_UNDEFINED;
        uint32 m_mipSlice = 0;
    };

    class VulkanImageShaderResourceView final : public VulkanImageViewBase<ShaderResourceView>
    {
        using BaseClass = VulkanImageViewBase<ShaderResourceView>;

    public:
        void UpdateTextureMips();

        using BaseClass::VulkanImageViewBase;
        using BaseClass::operator=;
    };

    class VulkanImageUnorderedAccessView final : public VulkanImageViewBase<UnorderedAccessView>
    {
        using BaseClass = VulkanImageViewBase<UnorderedAccessView>;

    public:
        using BaseClass::VulkanImageViewBase;
        using BaseClass::operator=;
    };

    class VulkanImageRenderTargetView final : public VulkanImageViewBase<RenderTargetView>
    {
        using BaseClass = VulkanImageViewBase<RenderTargetView>;

    public:
        using BaseClass::operator=;

        VulkanImageRenderTargetView( const VulkanTexture& owner, const ColorF& clearColor ) noexcept;

        ColorF GetClearColor() const;

    private:
        ColorF m_clearColor = ColorF::Black;
    };

    class VulkanImageDepthStencilView final : public VulkanImageViewBase<DepthStencilView>
    {
        using BaseClass = VulkanImageViewBase<DepthStencilView>;

    public:
        using BaseClass::operator=;

        VulkanImageDepthStencilView( const VulkanTexture& owner, float depthValue, uint8 stencilValue ) noexcept;

        float GetDepthClearValue() const;
        uint8 GetStencilClearValue() const;

    private:
        float m_depthClearValue = 0.f;
        uint8 m_stencilClearValue = 0;
    };

    class VulkanBufferView : public GraphicsApiResource
    {
    public:
        VkBufferView Resource() const
        {
            return m_view;
        }

        explicit VulkanBufferView( const VulkanBuffer& owner ) noexcept
            : m_owner( &owner ) {}

        VulkanBufferView( const VulkanBufferView& other )
        {
            *this = other;
        }

        VulkanBufferView& operator=( const VulkanBufferView& other )
        {
            if ( this != &other )
            {
                m_owner = other.m_owner;
                m_view = other.m_view;
            }

            return *this;
        }

        VulkanBufferView( VulkanBufferView&& other ) noexcept
        {
            *this = std::move( other );
        }

        VulkanBufferView& operator=( VulkanBufferView&& other ) noexcept
        {
            if ( this != &other )
            {
                m_owner = other.m_owner;
                m_view = other.m_view;

                other.m_view = nullptr;
                other.m_view = VK_NULL_HANDLE;
            }

            return *this;
        }

    private:
        virtual void InitResource() override;
        virtual void FreeResource() override;

        const VulkanBuffer* m_owner = nullptr;
        VkBufferView m_view = VK_NULL_HANDLE;
    };

    class VulkanBufferShaderResourceView final : public ShaderResourceView
    {
    public:
        VkBufferView Resource() const
        {
            return m_view->Resource();
        }

        VulkanBufferShaderResourceView( const GpuResource& owner, const RefHandle<VulkanBufferView>& view )
            : ShaderResourceView( owner )
            , m_view( view ) {};

    private:
        virtual void InitResource() override {}
        virtual void FreeResource() override
        {
            ShaderResourceView::FreeResource();

            m_view = nullptr;
        }

        RefHandle<VulkanBufferView> m_view;
    };

    class VulkanBufferUnorderedAccessView final : public UnorderedAccessView
    {
    public:
        VkBufferView Resource() const
        {
            return m_view->Resource();
        }

        VulkanBufferUnorderedAccessView( const GpuResource& owner, const RefHandle<VulkanBufferView>& view )
            : UnorderedAccessView( owner )
            , m_view( view ) {};

    private:
        virtual void InitResource() override {}
        virtual void FreeResource() override
        {
            UnorderedAccessView::FreeResource();

            m_view = nullptr;
        }

        RefHandle<VulkanBufferView> m_view;
    };
}
