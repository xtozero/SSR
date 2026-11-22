#pragma once

#include <span>

namespace agl
{
	class GpuResource;

	class ResourceViewBase : public GraphicsApiResource
	{
	public:
		const GpuResource* GetOwner() const;

		explicit ResourceViewBase( const GpuResource& owner );
		ResourceViewBase( const ResourceViewBase& other );
		ResourceViewBase& operator=( const ResourceViewBase& other );
		ResourceViewBase( ResourceViewBase&& other ) noexcept;
		ResourceViewBase& operator=( ResourceViewBase&& other ) noexcept;

	protected:
		virtual void FreeResource() override;

	private:
		const GpuResource* m_owner = nullptr;
	};

	class ShaderResourceView : public ResourceViewBase
	{
	public:
		explicit ShaderResourceView( const GpuResource& owner )
			: ResourceViewBase( owner ) {}
	};

	class UnorderedAccessView : public ResourceViewBase
	{
	public:
		explicit UnorderedAccessView( const GpuResource& owner )
			: ResourceViewBase( owner ) {}
	};

	class RenderTargetView : public ResourceViewBase
	{
	public:
		explicit RenderTargetView( const GpuResource& owner )
			: ResourceViewBase( owner ) {}
	};

	class DepthStencilView : public ResourceViewBase
	{
	public:
		explicit DepthStencilView( const GpuResource& owner )
			: ResourceViewBase( owner ) {}
	};

	template<typename ViewType>
	struct RasterOutputAttachment
	{
		ViewType* m_view = nullptr;
		RasterOutputLoadAction m_loadAction = RasterOutputLoadAction::NoAction;
	};

	using RenderTargetAttachment = RasterOutputAttachment<RenderTargetView>;
	using DepthStencilAttachment = RasterOutputAttachment<DepthStencilView>;

	struct RasterOutputAttachments
	{
		std::span<RenderTargetAttachment> m_rtAttachments;
		DepthStencilAttachment m_dsAttachment;
	};

	class IResourceViews
	{
	public:
		virtual ShaderResourceView* SRV() = 0;
		virtual const ShaderResourceView* SRV() const = 0;

		virtual UnorderedAccessView* UAV( uint32 mipSlice = 0 ) = 0;
		virtual const UnorderedAccessView* UAV( uint32 mipSlice = 0 ) const = 0;

		virtual RenderTargetView* RTV() = 0;
		virtual const RenderTargetView* RTV() const = 0;

		virtual DepthStencilView* DSV() = 0;
		virtual const DepthStencilView* DSV() const = 0;

		virtual ~IResourceViews() = default;
	};
}
