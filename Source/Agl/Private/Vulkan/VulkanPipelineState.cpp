#include "VulkanPipelineState.h"

namespace agl
{
    const VulkanGraphicsPipelineStateDesc& VulkanGraphicsPipelineState::GetDesc() const
    {
        return m_desc;
    }

    void VulkanGraphicsPipelineState::InitResource()
    {
    }

    void VulkanGraphicsPipelineState::FreeResource()
    {
    }

    void VulkanComputePipelineState::InitResource()
    {
    }

    void VulkanComputePipelineState::FreeResource()
    {
    }
}
