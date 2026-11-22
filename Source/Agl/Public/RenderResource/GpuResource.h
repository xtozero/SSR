#pragma once

#include "GraphicsApiResource.h"
#include "ResourceViews.h"

namespace agl
{
    class GpuResource : public GraphicsApiResource, public IResourceViews, public ITransitionable
    {};
}
