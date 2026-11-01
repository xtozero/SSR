#pragma once

#include "PipelineState.h"

#include <span>
#include <vector>

namespace agl
{
    class VulkanVertexLayout final : public VertexLayout
    {
    public:
        const VkPipelineVertexInputStateCreateInfo& GetCreateInfo() const
        {
            return m_createInfo;
        }

        explicit VulkanVertexLayout( const std::span<const VertexLayoutData>& layoutData );
        VulkanVertexLayout( const VulkanVertexLayout& ) = delete;
        VulkanVertexLayout( VulkanVertexLayout&& ) = delete;
        VulkanVertexLayout& operator=( const VulkanVertexLayout& ) = delete;
        VulkanVertexLayout& operator=( VulkanVertexLayout&& ) = delete;

    private:
        virtual void InitResource() override;
        virtual void FreeResource() override;

        VkPipelineVertexInputStateCreateInfo m_createInfo = {};
        std::vector<VkVertexInputBindingDescription> m_bindingDescriptions;
        std::vector<VkVertexInputAttributeDescription> m_attributeDescriptions;
    };
}
