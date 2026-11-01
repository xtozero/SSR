#include "VulkanVertexLayout.h"

namespace agl
{
    void VulkanVertexLayout::InitResource()
    {
    }

    void VulkanVertexLayout::FreeResource()
    {
    }

    VulkanVertexLayout::VulkanVertexLayout( const std::span<const VertexLayoutData>& layoutData )
    {
        m_bindingDescriptions.resize( layoutData.size() );
        m_attributeDescriptions.resize( layoutData.size() );

        for ( int32 i = 0; i < layoutData.size(); ++i )
        {
            m_bindingDescriptions[i] = {
                .binding = layoutData[i].m_slot,
                .stride = layoutData[i].m_stride,
                .inputRate = layoutData[i].m_isInstanceData ? VK_VERTEX_INPUT_RATE_INSTANCE : VK_VERTEX_INPUT_RATE_VERTEX,
            };

            m_attributeDescriptions[i] = {
                .location = layoutData[i].m_slot,
                .binding = layoutData[i].m_slot,
                .format = VulkanFlagConvertor::ConvertToFormat( layoutData[i].m_format ),
                .offset = 0,
            };
        }

        m_createInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
            .vertexBindingDescriptionCount = static_cast<uint32>( m_bindingDescriptions.size() ),
            .pVertexBindingDescriptions = m_bindingDescriptions.data(),
            .vertexAttributeDescriptionCount = static_cast<uint32>( m_attributeDescriptions.size() ),
            .pVertexAttributeDescriptions = m_attributeDescriptions.data(),
        };
    }
}
