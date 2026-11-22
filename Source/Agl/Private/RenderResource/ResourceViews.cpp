#include "ResourceViews.h"

#include "GpuResource.h"

namespace agl
{
    const GpuResource* ResourceViewBase::GetOwner() const
    {
        return m_owner;
    }

    ResourceViewBase::ResourceViewBase( const GpuResource& owner )
        : m_owner( &owner )
    {
        m_isBuffer = owner.IsBuffer();
        m_isTexture = owner.IsTexture();
    }

    ResourceViewBase::ResourceViewBase( const ResourceViewBase& other )
    {
        *this = other;
    }

    ResourceViewBase& ResourceViewBase::operator=( const ResourceViewBase& other )
    {
        if ( this != &other )
        {
            m_owner = other.m_owner;
        }

        return *this;
    }

    ResourceViewBase::ResourceViewBase( ResourceViewBase&& other ) noexcept
    {
        *this = std::move( other );
    }

    ResourceViewBase& ResourceViewBase::operator=( ResourceViewBase&& other ) noexcept
    {
        if ( this != &other )
        {
            m_owner = other.m_owner;

            other.m_owner = nullptr;
        }

        return *this;
    }

    void ResourceViewBase::FreeResource()
    {
        m_owner = nullptr;
    }
}
