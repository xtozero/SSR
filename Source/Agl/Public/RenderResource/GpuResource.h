#pragma once

#include "GraphicsApiResource.h"
#include "ResourceViews.h"

namespace agl
{
    class GpuResource : public GraphicsApiResource, public IResourceViews, public ITransitionable
    {
    public:
        virtual void* Resource() const = 0;

        virtual ResourceState GetResourceState() const override
        {
            return m_state;
        }

        virtual void SetResourceState( ResourceState state ) override
        {
            m_state = state;
        }

        explicit GpuResource( ResourceState initialState )
            : m_initialState( initialState )
            , m_state( initialState ) {}

    protected:
        ResourceState GetInitialState() const
        {
            return m_initialState;
        }

    private:
        const ResourceState m_initialState = ResourceState::Common;
        ResourceState m_state = ResourceState::Common;
    };
}
