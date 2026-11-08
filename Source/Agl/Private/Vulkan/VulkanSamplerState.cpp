#include "VulkanSamplerState.h"

#include "VulkanFlagConverter.h"

using ::agl::SamplerStateDesc;
using ::agl::TextureFilter;
using ::agl::VulkanFlagConverter;

namespace
{
    VkSamplerCreateInfo ConverToCreateInfo( const SamplerStateDesc& desc )
    {
        bool anisotropyEnable = HasAllFlags( desc.m_filter, TextureFilter::Anisotropic );
        bool compareEnable = HasAnyFlags( desc.m_filter, TextureFilter::Comparison );

        return VkSamplerCreateInfo{
            .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
            .magFilter = VulkanFlagConverter::ConvertToMagFilter( desc.m_filter ),
            .minFilter = VulkanFlagConverter::ConvertToMinFilter( desc.m_filter ),
            .mipmapMode = VulkanFlagConverter::ConvertToMipmapMode( desc.m_filter ),
            .addressModeU = VulkanFlagConverter::ConvertToAddressMode( desc.m_addressU ),
            .addressModeV = VulkanFlagConverter::ConvertToAddressMode( desc.m_addressV ),
            .addressModeW = VulkanFlagConverter::ConvertToAddressMode( desc.m_addressW ),
            .mipLodBias = desc.m_mipLODBias,
            .anisotropyEnable = anisotropyEnable,
            .maxAnisotropy = static_cast<float>( desc.m_maxAnisotropy ),
            .compareEnable = compareEnable,
            .compareOp = VulkanFlagConverter::ConvertToCompareOp( desc.m_comparisonFunc ),
            .minLod = desc.m_minLOD,
            .maxLod = desc.m_maxLOD,
            // .borderColor = desc.m_borderColor, // TODO
            .unnormalizedCoordinates = VK_FALSE,
        };
    }
}

namespace agl
{
    const VkSampler& VulkanSamplerState::Resource() const
    {
        return m_sampler;
    }

    VulkanSamplerState::VulkanSamplerState( const SamplerStateDesc& desc )
        : m_createInfo( ConverToCreateInfo( desc ) )
    {
    }

    void VulkanSamplerState::InitResource()
    {
        VkResult result = vkCreateSampler( VulkanDevice(), &m_createInfo, nullptr, &m_sampler );
        assert( result == VK_SUCCESS );
    }

    void VulkanSamplerState::FreeResource()
    {
        if ( m_sampler != VK_NULL_HANDLE )
        {
            vkDestroySampler( VulkanDevice(), m_sampler, nullptr );
        }
    }
}
