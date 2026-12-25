#include "VulkanFlagConverter.h"

namespace agl
{
    VkFormat VulkanFlagConverter::ConvertToFormat( ResourceFormat format )
    {
        switch ( format )
        {
        case ResourceFormat::Unknown:
            return VK_FORMAT_UNDEFINED;
        case ResourceFormat::R32G32B32A32_TYPELESS:
            break;
        case ResourceFormat::R32G32B32A32_FLOAT:
            return VK_FORMAT_R32G32B32A32_SFLOAT;
        case ResourceFormat::R32G32B32A32_UINT:
            return VK_FORMAT_R32G32B32A32_UINT;
        case ResourceFormat::R32G32B32A32_SINT:
            return VK_FORMAT_R32G32B32A32_SINT;
        case ResourceFormat::R32G32B32_TYPELESS:
            break;
        case ResourceFormat::R32G32B32_FLOAT:
            return VK_FORMAT_R32G32B32_SFLOAT;
        case ResourceFormat::R32G32B32_UINT:
            return VK_FORMAT_R32G32B32_UINT;
        case ResourceFormat::R32G32B32_SINT:
            return VK_FORMAT_R32G32B32_SINT;
        case ResourceFormat::R16G16B16A16_TYPELESS:
            break;
        case ResourceFormat::R16G16B16A16_FLOAT:
            return VK_FORMAT_R16G16B16A16_SFLOAT;
        case ResourceFormat::R16G16B16A16_UNORM:
            return VK_FORMAT_R16G16B16A16_UNORM;
        case ResourceFormat::R16G16B16A16_UINT:
            return VK_FORMAT_R16G16B16A16_UINT;
        case ResourceFormat::R16G16B16A16_SNORM:
            return VK_FORMAT_R16G16B16A16_SNORM;
        case ResourceFormat::R16G16B16A16_SINT:
            return VK_FORMAT_R16G16B16A16_SINT;
        case ResourceFormat::R32G32_TYPELESS:
            break;
        case ResourceFormat::R32G32_FLOAT:
            return VK_FORMAT_R32G32_SFLOAT;
        case ResourceFormat::R32G32_UINT:
            return VK_FORMAT_R32G32_UINT;
        case ResourceFormat::R32G32_SINT:
            return VK_FORMAT_R32G32_SINT;
        case ResourceFormat::R32G8X24_TYPELESS:
            break;
        case ResourceFormat::D32_FLOAT_S8X24_UINT:
            return VK_FORMAT_D32_SFLOAT_S8_UINT;
        case ResourceFormat::R32_FLOAT_X8X24_TYPELESS:
            break;
        case ResourceFormat::X32_TYPELESS_G8X24_UINT:
            break;
        case ResourceFormat::R10G10B10A2_TYPELESS:
            break;
        case ResourceFormat::R10G10B10A2_UNORM:
            return VK_FORMAT_A2B10G10R10_UNORM_PACK32;
        case ResourceFormat::R10G10B10A2_UINT:
            return VK_FORMAT_A2B10G10R10_UINT_PACK32;
        case ResourceFormat::R11G11B10_FLOAT:
            return VK_FORMAT_B10G11R11_UFLOAT_PACK32;
        case ResourceFormat::R8G8B8A8_TYPELESS:
            break;
        case ResourceFormat::R8G8B8A8_UNORM:
            return VK_FORMAT_R8G8B8A8_UNORM;
        case ResourceFormat::R8G8B8A8_UNORM_SRGB:
            return VK_FORMAT_R8G8B8A8_SRGB;
        case ResourceFormat::R8G8B8A8_UINT:
            return VK_FORMAT_R8G8B8A8_UINT;
        case ResourceFormat::R8G8B8A8_SNORM:
            return VK_FORMAT_R8G8B8A8_SNORM;
        case ResourceFormat::R8G8B8A8_SINT:
            return VK_FORMAT_R8G8B8A8_SINT;
        case ResourceFormat::R16G16_TYPELESS:
            break;
        case ResourceFormat::R16G16_FLOAT:
            return VK_FORMAT_R16G16_SFLOAT;
        case ResourceFormat::R16G16_UNORM:
            return VK_FORMAT_R16G16_UNORM;
        case ResourceFormat::R16G16_UINT:
            return VK_FORMAT_R16G16_UINT;
        case ResourceFormat::R16G16_SNORM:
            return VK_FORMAT_R16G16_SNORM;
        case ResourceFormat::R16G16_SINT:
            return VK_FORMAT_R16G16_SINT;
        case ResourceFormat::R32_TYPELESS:
            break;
        case ResourceFormat::D32_FLOAT:
            return VK_FORMAT_D32_SFLOAT;
        case ResourceFormat::R32_FLOAT:
            return VK_FORMAT_R32_SFLOAT;
        case ResourceFormat::R32_UINT:
            return VK_FORMAT_R32_UINT;
        case ResourceFormat::R32_SINT:
            return VK_FORMAT_R32_SINT;
        case ResourceFormat::R24G8_TYPELESS:
            break;
        case ResourceFormat::D24_UNORM_S8_UINT:
            return VK_FORMAT_D24_UNORM_S8_UINT;
        case ResourceFormat::R24_UNORM_X8_TYPELESS:
            break;
        case ResourceFormat::X24_TYPELESS_G8_UINT:
            break;
        case ResourceFormat::R8G8_TYPELESS:
            break;
        case ResourceFormat::R8G8_UNORM:
            return VK_FORMAT_R8G8_UNORM;
        case ResourceFormat::R8G8_UINT:
            return VK_FORMAT_R8G8_UINT;
        case ResourceFormat::R8G8_SNORM:
            return VK_FORMAT_R8G8_SNORM;
        case ResourceFormat::R8G8_SINT:
            return VK_FORMAT_R8G8_SINT;
        case ResourceFormat::R16_TYPELESS:
            break;
        case ResourceFormat::R16_FLOAT:
            return VK_FORMAT_R16_SFLOAT;
        case ResourceFormat::D16_UNORM:
            return VK_FORMAT_D16_UNORM;
        case ResourceFormat::R16_UNORM:
            return VK_FORMAT_R16_UNORM;
        case ResourceFormat::R16_UINT:
            return VK_FORMAT_R16_UINT;
        case ResourceFormat::R16_SNORM:
            return VK_FORMAT_R16_SNORM;
        case ResourceFormat::R16_SINT:
            return VK_FORMAT_R16_SINT;
        case ResourceFormat::R8_TYPELESS:
            break;
        case ResourceFormat::R8_UNORM:
            return VK_FORMAT_R8_UNORM;
        case ResourceFormat::R8_UINT:
            return VK_FORMAT_R8_UINT;
        case ResourceFormat::R8_SNORM:
            return VK_FORMAT_R8_SNORM;
        case ResourceFormat::R8_SINT:
            return VK_FORMAT_R8_SINT;
        case ResourceFormat::A8_UNORM:
            return VK_FORMAT_A8_UNORM;
        case ResourceFormat::R1_UNORM:
            break;
        case ResourceFormat::R9G9B9E5_SHAREDEXP:
            return VK_FORMAT_E5B9G9R9_UFLOAT_PACK32;
        case ResourceFormat::R8G8_B8G8_UNORM:
            return VK_FORMAT_G8B8G8R8_422_UNORM;
        case ResourceFormat::G8R8_G8B8_UNORM:
            return VK_FORMAT_B8G8R8G8_422_UNORM;
        case ResourceFormat::BC1_TYPELESS:
            break;
        case ResourceFormat::BC1_UNORM:
            // TODO
            return VK_FORMAT_BC1_RGBA_UNORM_BLOCK;
        case ResourceFormat::BC1_UNORM_SRGB:
            // TODO
            return VK_FORMAT_BC1_RGBA_SRGB_BLOCK;
        case ResourceFormat::BC2_TYPELESS:
            break;
        case ResourceFormat::BC2_UNORM:
            return VK_FORMAT_BC2_UNORM_BLOCK;
        case ResourceFormat::BC2_UNORM_SRGB:
            return VK_FORMAT_BC2_SRGB_BLOCK;
        case ResourceFormat::BC3_TYPELESS:
            break;
        case ResourceFormat::BC3_UNORM:
            return VK_FORMAT_BC3_UNORM_BLOCK;
        case ResourceFormat::BC3_UNORM_SRGB:
            return VK_FORMAT_BC3_SRGB_BLOCK;
        case ResourceFormat::BC4_TYPELESS:
            break;
        case ResourceFormat::BC4_UNORM:
            return VK_FORMAT_BC4_UNORM_BLOCK;
        case ResourceFormat::BC4_SNORM:
            return VK_FORMAT_BC4_SNORM_BLOCK;
        case ResourceFormat::BC5_TYPELESS:
            break;
        case ResourceFormat::BC5_UNORM:
            return VK_FORMAT_BC5_UNORM_BLOCK;
        case ResourceFormat::BC5_SNORM:
            return VK_FORMAT_BC5_SNORM_BLOCK;
        case ResourceFormat::B5G6R5_UNORM:
            break;
        case ResourceFormat::B5G5R5A1_UNORM:
            break;
        case ResourceFormat::B8G8R8A8_UNORM:
            break;
        case ResourceFormat::B8G8R8X8_UNORM:
            break;
        case ResourceFormat::R10G10B10_XR_BIAS_A2_UNORM:
            break;
        case ResourceFormat::B8G8R8A8_TYPELESS:
            break;
        case ResourceFormat::B8G8R8A8_UNORM_SRGB:
            break;
        case ResourceFormat::B8G8R8X8_TYPELESS:
            break;
        case ResourceFormat::B8G8R8X8_UNORM_SRGB:
            break;
        case ResourceFormat::BC6H_TYPELESS:
            break;
        case ResourceFormat::BC6H_UF16:
            return VK_FORMAT_BC6H_UFLOAT_BLOCK;
        case ResourceFormat::BC6H_SF16:
            return VK_FORMAT_BC6H_SFLOAT_BLOCK;
        case ResourceFormat::BC7_TYPELESS:
            break;
        case ResourceFormat::BC7_UNORM:
            return VK_FORMAT_BC7_UNORM_BLOCK;
        case ResourceFormat::BC7_UNORM_SRGB:
            return VK_FORMAT_BC7_SRGB_BLOCK;
        }

        assert( false );
        return VK_FORMAT_UNDEFINED;
    }

    ResourceFormat VulkanFlagConverter::ConvertToResourceFormat( VkFormat format )
    {
        switch ( format )
        {
        case VK_FORMAT_UNDEFINED:
            return ResourceFormat::Unknown;
        case VK_FORMAT_R4G4_UNORM_PACK8:
            break;
        case VK_FORMAT_R4G4B4A4_UNORM_PACK16:
            break;
        case VK_FORMAT_B4G4R4A4_UNORM_PACK16:
            break;
        case VK_FORMAT_R5G6B5_UNORM_PACK16:
            break;
        case VK_FORMAT_B5G6R5_UNORM_PACK16:
            break;
        case VK_FORMAT_R5G5B5A1_UNORM_PACK16:
            break;
        case VK_FORMAT_B5G5R5A1_UNORM_PACK16:
            break;
        case VK_FORMAT_A1R5G5B5_UNORM_PACK16:
            break;
        case VK_FORMAT_R8_UNORM:
            return ResourceFormat::R8_UNORM;
        case VK_FORMAT_R8_SNORM:
            return ResourceFormat::R8_SNORM;
        case VK_FORMAT_R8_USCALED:
            break;
        case VK_FORMAT_R8_SSCALED:
            break;
        case VK_FORMAT_R8_UINT:
            return ResourceFormat::R8_UINT;
        case VK_FORMAT_R8_SINT:
            return ResourceFormat::R8_SINT;
        case VK_FORMAT_R8_SRGB:
            break;
        case VK_FORMAT_R8G8_UNORM:
            return ResourceFormat::R8G8_UNORM;
        case VK_FORMAT_R8G8_SNORM:
            return ResourceFormat::R8G8_SNORM;
        case VK_FORMAT_R8G8_USCALED:
            break;
        case VK_FORMAT_R8G8_SSCALED:
            break;
        case VK_FORMAT_R8G8_UINT:
            return ResourceFormat::R8G8_UINT;
        case VK_FORMAT_R8G8_SINT:
            return ResourceFormat::R8G8_SINT;
        case VK_FORMAT_R8G8_SRGB:
            break;
        case VK_FORMAT_R8G8B8_UNORM:
            break;
        case VK_FORMAT_R8G8B8_SNORM:
            break;
        case VK_FORMAT_R8G8B8_USCALED:
            break;
        case VK_FORMAT_R8G8B8_SSCALED:
            break;
        case VK_FORMAT_R8G8B8_UINT:
            break;
        case VK_FORMAT_R8G8B8_SINT:
            break;
        case VK_FORMAT_R8G8B8_SRGB:
            break;
        case VK_FORMAT_B8G8R8_UNORM:
            break;
        case VK_FORMAT_B8G8R8_SNORM:
            break;
        case VK_FORMAT_B8G8R8_USCALED:
            break;
        case VK_FORMAT_B8G8R8_SSCALED:
            break;
        case VK_FORMAT_B8G8R8_UINT:
            break;
        case VK_FORMAT_B8G8R8_SINT:
            break;
        case VK_FORMAT_B8G8R8_SRGB:
            break;
        case VK_FORMAT_R8G8B8A8_UNORM:
            return ResourceFormat::R8G8B8A8_UNORM;
        case VK_FORMAT_R8G8B8A8_SNORM:
            return ResourceFormat::R8G8B8A8_SNORM;
        case VK_FORMAT_R8G8B8A8_USCALED:
            break;
        case VK_FORMAT_R8G8B8A8_SSCALED:
            break;
        case VK_FORMAT_R8G8B8A8_UINT:
            return ResourceFormat::R8G8B8A8_UINT;
        case VK_FORMAT_R8G8B8A8_SINT:
            return ResourceFormat::R8G8B8A8_SINT;
        case VK_FORMAT_R8G8B8A8_SRGB:
            return ResourceFormat::R8G8B8A8_UNORM_SRGB;
        case VK_FORMAT_B8G8R8A8_UNORM:
            break;
        case VK_FORMAT_B8G8R8A8_SNORM:
            break;
        case VK_FORMAT_B8G8R8A8_USCALED:
            break;
        case VK_FORMAT_B8G8R8A8_SSCALED:
            break;
        case VK_FORMAT_B8G8R8A8_UINT:
            break;
        case VK_FORMAT_B8G8R8A8_SINT:
            break;
        case VK_FORMAT_B8G8R8A8_SRGB:
            break;
        case VK_FORMAT_A8B8G8R8_UNORM_PACK32:
            break;
        case VK_FORMAT_A8B8G8R8_SNORM_PACK32:
            break;
        case VK_FORMAT_A8B8G8R8_USCALED_PACK32:
            break;
        case VK_FORMAT_A8B8G8R8_SSCALED_PACK32:
            break;
        case VK_FORMAT_A8B8G8R8_UINT_PACK32:
            break;
        case VK_FORMAT_A8B8G8R8_SINT_PACK32:
            break;
        case VK_FORMAT_A8B8G8R8_SRGB_PACK32:
            break;
        case VK_FORMAT_A2R10G10B10_UNORM_PACK32:
            break;
        case VK_FORMAT_A2R10G10B10_SNORM_PACK32:
            break;
        case VK_FORMAT_A2R10G10B10_USCALED_PACK32:
            break;
        case VK_FORMAT_A2R10G10B10_SSCALED_PACK32:
            break;
        case VK_FORMAT_A2R10G10B10_UINT_PACK32:
            break;
        case VK_FORMAT_A2R10G10B10_SINT_PACK32:
            break;
        case VK_FORMAT_A2B10G10R10_UNORM_PACK32:
            return ResourceFormat::R10G10B10A2_UNORM;
        case VK_FORMAT_A2B10G10R10_SNORM_PACK32:
            break;
        case VK_FORMAT_A2B10G10R10_USCALED_PACK32:
            break;
        case VK_FORMAT_A2B10G10R10_SSCALED_PACK32:
            break;
        case VK_FORMAT_A2B10G10R10_UINT_PACK32:
            return ResourceFormat::R10G10B10A2_UINT;
        case VK_FORMAT_A2B10G10R10_SINT_PACK32:
            break;
        case VK_FORMAT_R16_UNORM:
            return ResourceFormat::R16_UNORM;
        case VK_FORMAT_R16_SNORM:
            return ResourceFormat::R16_SNORM;
        case VK_FORMAT_R16_USCALED:
            break;
        case VK_FORMAT_R16_SSCALED:
            break;
        case VK_FORMAT_R16_UINT:
            return ResourceFormat::R16_UINT;
        case VK_FORMAT_R16_SINT:
            return ResourceFormat::R16_SINT;
        case VK_FORMAT_R16_SFLOAT:
            return ResourceFormat::R16_FLOAT;
        case VK_FORMAT_R16G16_UNORM:
            return ResourceFormat::R16G16_UNORM;
        case VK_FORMAT_R16G16_SNORM:
            return ResourceFormat::R16G16_SNORM;
        case VK_FORMAT_R16G16_USCALED:
            break;
        case VK_FORMAT_R16G16_SSCALED:
            break;
        case VK_FORMAT_R16G16_UINT:
            return ResourceFormat::R16G16_UINT;
        case VK_FORMAT_R16G16_SINT:
            return ResourceFormat::R16G16_SINT;
        case VK_FORMAT_R16G16_SFLOAT:
            return ResourceFormat::R16G16_FLOAT;
        case VK_FORMAT_R16G16B16_UNORM:
            break;
        case VK_FORMAT_R16G16B16_SNORM:
            break;
        case VK_FORMAT_R16G16B16_USCALED:
            break;
        case VK_FORMAT_R16G16B16_SSCALED:
            break;
        case VK_FORMAT_R16G16B16_UINT:
            break;
        case VK_FORMAT_R16G16B16_SINT:
            break;
        case VK_FORMAT_R16G16B16_SFLOAT:
            break;
        case VK_FORMAT_R16G16B16A16_UNORM:
            return ResourceFormat::R16G16B16A16_UNORM;
        case VK_FORMAT_R16G16B16A16_SNORM:
            return ResourceFormat::R16G16B16A16_SNORM;
        case VK_FORMAT_R16G16B16A16_USCALED:
            break;
        case VK_FORMAT_R16G16B16A16_SSCALED:
            break;
        case VK_FORMAT_R16G16B16A16_UINT:
            return ResourceFormat::R16G16B16A16_UINT;
        case VK_FORMAT_R16G16B16A16_SINT:
            return ResourceFormat::R16G16B16A16_SINT;
        case VK_FORMAT_R16G16B16A16_SFLOAT:
            return ResourceFormat::R16G16B16A16_FLOAT;
        case VK_FORMAT_R32_UINT:
            return ResourceFormat::R32_UINT;
        case VK_FORMAT_R32_SINT:
            return ResourceFormat::R32_SINT;
        case VK_FORMAT_R32_SFLOAT:
            return ResourceFormat::R32_FLOAT;
        case VK_FORMAT_R32G32_UINT:
            return ResourceFormat::R32G32_UINT;
        case VK_FORMAT_R32G32_SINT:
            return ResourceFormat::R32G32_SINT;
        case VK_FORMAT_R32G32_SFLOAT:
            return ResourceFormat::R32G32_FLOAT;
        case VK_FORMAT_R32G32B32_UINT:
            return ResourceFormat::R32G32B32_UINT;
        case VK_FORMAT_R32G32B32_SINT:
            return ResourceFormat::R32G32B32_SINT;
        case VK_FORMAT_R32G32B32_SFLOAT:
            return ResourceFormat::R32G32B32_FLOAT;
        case VK_FORMAT_R32G32B32A32_UINT:
            return ResourceFormat::R32G32B32A32_UINT;
        case VK_FORMAT_R32G32B32A32_SINT:
            return ResourceFormat::R32G32B32A32_SINT;
        case VK_FORMAT_R32G32B32A32_SFLOAT:
            return ResourceFormat::R32G32B32A32_FLOAT;
        case VK_FORMAT_R64_UINT:
            break;
        case VK_FORMAT_R64_SINT:
            break;
        case VK_FORMAT_R64_SFLOAT:
            break;
        case VK_FORMAT_R64G64_UINT:
            break;
        case VK_FORMAT_R64G64_SINT:
            break;
        case VK_FORMAT_R64G64_SFLOAT:
            break;
        case VK_FORMAT_R64G64B64_UINT:
            break;
        case VK_FORMAT_R64G64B64_SINT:
            break;
        case VK_FORMAT_R64G64B64_SFLOAT:
            break;
        case VK_FORMAT_R64G64B64A64_UINT:
            break;
        case VK_FORMAT_R64G64B64A64_SINT:
            break;
        case VK_FORMAT_R64G64B64A64_SFLOAT:
            break;
        case VK_FORMAT_B10G11R11_UFLOAT_PACK32:
            return ResourceFormat::R11G11B10_FLOAT;
        case VK_FORMAT_E5B9G9R9_UFLOAT_PACK32:
            return ResourceFormat::R9G9B9E5_SHAREDEXP;
        case VK_FORMAT_D16_UNORM:
            return ResourceFormat::D16_UNORM;
        case VK_FORMAT_X8_D24_UNORM_PACK32:
            break;
        case VK_FORMAT_D32_SFLOAT:
            return ResourceFormat::D32_FLOAT;
        case VK_FORMAT_S8_UINT:
            break;
        case VK_FORMAT_D16_UNORM_S8_UINT:
            break;
        case VK_FORMAT_D24_UNORM_S8_UINT:
            return ResourceFormat::D24_UNORM_S8_UINT;
        case VK_FORMAT_D32_SFLOAT_S8_UINT:
            return ResourceFormat::D32_FLOAT_S8X24_UINT;
        case VK_FORMAT_BC1_RGB_UNORM_BLOCK:
            break;
        case VK_FORMAT_BC1_RGB_SRGB_BLOCK:
            break;
        case VK_FORMAT_BC1_RGBA_UNORM_BLOCK:
            break;
        case VK_FORMAT_BC1_RGBA_SRGB_BLOCK:
            break;
        case VK_FORMAT_BC2_UNORM_BLOCK:
            return ResourceFormat::BC2_UNORM;
        case VK_FORMAT_BC2_SRGB_BLOCK:
            return ResourceFormat::BC2_UNORM_SRGB;
        case VK_FORMAT_BC3_UNORM_BLOCK:
            return ResourceFormat::BC3_UNORM;
        case VK_FORMAT_BC3_SRGB_BLOCK:
            return ResourceFormat::BC3_UNORM_SRGB;
        case VK_FORMAT_BC4_UNORM_BLOCK:
            return ResourceFormat::BC4_UNORM;
        case VK_FORMAT_BC4_SNORM_BLOCK:
            return ResourceFormat::BC4_SNORM;
        case VK_FORMAT_BC5_UNORM_BLOCK:
            return ResourceFormat::BC5_UNORM;
        case VK_FORMAT_BC5_SNORM_BLOCK:
            return ResourceFormat::BC5_SNORM;
        case VK_FORMAT_BC6H_UFLOAT_BLOCK:
            return ResourceFormat::BC6H_UF16;
        case VK_FORMAT_BC6H_SFLOAT_BLOCK:
            return ResourceFormat::BC6H_SF16;
        case VK_FORMAT_BC7_UNORM_BLOCK:
            return ResourceFormat::BC7_UNORM;
        case VK_FORMAT_BC7_SRGB_BLOCK:
            return ResourceFormat::BC7_UNORM_SRGB;
        case VK_FORMAT_ETC2_R8G8B8_UNORM_BLOCK:
            break;
        case VK_FORMAT_ETC2_R8G8B8_SRGB_BLOCK:
            break;
        case VK_FORMAT_ETC2_R8G8B8A1_UNORM_BLOCK:
            break;
        case VK_FORMAT_ETC2_R8G8B8A1_SRGB_BLOCK:
            break;
        case VK_FORMAT_ETC2_R8G8B8A8_UNORM_BLOCK:
            break;
        case VK_FORMAT_ETC2_R8G8B8A8_SRGB_BLOCK:
            break;
        case VK_FORMAT_EAC_R11_UNORM_BLOCK:
            break;
        case VK_FORMAT_EAC_R11_SNORM_BLOCK:
            break;
        case VK_FORMAT_EAC_R11G11_UNORM_BLOCK:
            break;
        case VK_FORMAT_EAC_R11G11_SNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_4x4_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_4x4_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_5x4_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_5x4_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_5x5_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_5x5_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_6x5_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_6x5_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_6x6_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_6x6_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_8x5_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_8x5_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_8x6_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_8x6_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_8x8_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_8x8_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x5_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x5_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x6_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x6_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x8_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x8_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x10_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x10_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_12x10_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_12x10_SRGB_BLOCK:
            break;
        case VK_FORMAT_ASTC_12x12_UNORM_BLOCK:
            break;
        case VK_FORMAT_ASTC_12x12_SRGB_BLOCK:
            break;
        case VK_FORMAT_G8B8G8R8_422_UNORM:
            return ResourceFormat::R8G8_B8G8_UNORM;
        case VK_FORMAT_B8G8R8G8_422_UNORM:
            return ResourceFormat::G8R8_G8B8_UNORM;
        case VK_FORMAT_G8_B8_R8_3PLANE_420_UNORM:
            break;
        case VK_FORMAT_G8_B8R8_2PLANE_420_UNORM:
            break;
        case VK_FORMAT_G8_B8_R8_3PLANE_422_UNORM:
            break;
        case VK_FORMAT_G8_B8R8_2PLANE_422_UNORM:
            break;
        case VK_FORMAT_G8_B8_R8_3PLANE_444_UNORM:
            break;
        case VK_FORMAT_R10X6_UNORM_PACK16:
            break;
        case VK_FORMAT_R10X6G10X6_UNORM_2PACK16:
            break;
        case VK_FORMAT_R10X6G10X6B10X6A10X6_UNORM_4PACK16:
            break;
        case VK_FORMAT_G10X6B10X6G10X6R10X6_422_UNORM_4PACK16:
            break;
        case VK_FORMAT_B10X6G10X6R10X6G10X6_422_UNORM_4PACK16:
            break;
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16:
            break;
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16:
            break;
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16:
            break;
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16:
            break;
        case VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16:
            break;
        case VK_FORMAT_R12X4_UNORM_PACK16:
            break;
        case VK_FORMAT_R12X4G12X4_UNORM_2PACK16:
            break;
        case VK_FORMAT_R12X4G12X4B12X4A12X4_UNORM_4PACK16:
            break;
        case VK_FORMAT_G12X4B12X4G12X4R12X4_422_UNORM_4PACK16:
            break;
        case VK_FORMAT_B12X4G12X4R12X4G12X4_422_UNORM_4PACK16:
            break;
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16:
            break;
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16:
            break;
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16:
            break;
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16:
            break;
        case VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16:
            break;
        case VK_FORMAT_G16B16G16R16_422_UNORM:
            break;
        case VK_FORMAT_B16G16R16G16_422_UNORM:
            break;
        case VK_FORMAT_G16_B16_R16_3PLANE_420_UNORM:
            break;
        case VK_FORMAT_G16_B16R16_2PLANE_420_UNORM:
            break;
        case VK_FORMAT_G16_B16_R16_3PLANE_422_UNORM:
            break;
        case VK_FORMAT_G16_B16R16_2PLANE_422_UNORM:
            break;
        case VK_FORMAT_G16_B16_R16_3PLANE_444_UNORM:
            break;
        case VK_FORMAT_G8_B8R8_2PLANE_444_UNORM:
            break;
        case VK_FORMAT_G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16:
            break;
        case VK_FORMAT_G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16:
            break;
        case VK_FORMAT_G16_B16R16_2PLANE_444_UNORM:
            break;
        case VK_FORMAT_A4R4G4B4_UNORM_PACK16:
            break;
        case VK_FORMAT_A4B4G4R4_UNORM_PACK16:
            break;
        case VK_FORMAT_ASTC_4x4_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_5x4_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_5x5_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_6x5_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_6x6_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_8x5_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_8x6_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_8x8_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x5_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x6_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x8_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_10x10_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_12x10_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_ASTC_12x12_SFLOAT_BLOCK:
            break;
        case VK_FORMAT_A1B5G5R5_UNORM_PACK16:
            break;
        case VK_FORMAT_A8_UNORM:
            return ResourceFormat::A8_UNORM;
        case VK_FORMAT_PVRTC1_2BPP_UNORM_BLOCK_IMG:
            break;
        case VK_FORMAT_PVRTC1_4BPP_UNORM_BLOCK_IMG:
            break;
        case VK_FORMAT_PVRTC2_2BPP_UNORM_BLOCK_IMG:
            break;
        case VK_FORMAT_PVRTC2_4BPP_UNORM_BLOCK_IMG:
            break;
        case VK_FORMAT_PVRTC1_2BPP_SRGB_BLOCK_IMG:
            break;
        case VK_FORMAT_PVRTC1_4BPP_SRGB_BLOCK_IMG:
            break;
        case VK_FORMAT_PVRTC2_2BPP_SRGB_BLOCK_IMG:
            break;
        case VK_FORMAT_PVRTC2_4BPP_SRGB_BLOCK_IMG:
            break;
        case VK_FORMAT_ASTC_3x3x3_UNORM_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_3x3x3_SRGB_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_3x3x3_SFLOAT_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_4x3x3_UNORM_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_4x3x3_SRGB_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_4x3x3_SFLOAT_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_4x4x3_UNORM_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_4x4x3_SRGB_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_4x4x3_SFLOAT_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_4x4x4_UNORM_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_4x4x4_SRGB_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_4x4x4_SFLOAT_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_5x4x4_UNORM_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_5x4x4_SRGB_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_5x4x4_SFLOAT_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_5x5x4_UNORM_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_5x5x4_SRGB_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_5x5x4_SFLOAT_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_5x5x5_UNORM_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_5x5x5_SRGB_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_5x5x5_SFLOAT_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_6x5x5_UNORM_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_6x5x5_SRGB_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_6x5x5_SFLOAT_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_6x6x5_UNORM_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_6x6x5_SRGB_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_6x6x5_SFLOAT_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_6x6x6_UNORM_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_6x6x6_SRGB_BLOCK_EXT:
            break;
        case VK_FORMAT_ASTC_6x6x6_SFLOAT_BLOCK_EXT:
            break;
        case VK_FORMAT_R8_BOOL_ARM:
            break;
        case VK_FORMAT_R16_SFLOAT_FPENCODING_BFLOAT16_ARM:
            break;
        case VK_FORMAT_R8_SFLOAT_FPENCODING_FLOAT8E4M3_ARM:
            break;
        case VK_FORMAT_R8_SFLOAT_FPENCODING_FLOAT8E5M2_ARM:
            break;
        case VK_FORMAT_R16G16_SFIXED5_NV:
            break;
        case VK_FORMAT_R10X6_UINT_PACK16_ARM:
            break;
        case VK_FORMAT_R10X6G10X6_UINT_2PACK16_ARM:
            break;
        case VK_FORMAT_R10X6G10X6B10X6A10X6_UINT_4PACK16_ARM:
            break;
        case VK_FORMAT_R12X4_UINT_PACK16_ARM:
            break;
        case VK_FORMAT_R12X4G12X4_UINT_2PACK16_ARM:
            break;
        case VK_FORMAT_R12X4G12X4B12X4A12X4_UINT_4PACK16_ARM:
            break;
        case VK_FORMAT_R14X2_UINT_PACK16_ARM:
            break;
        case VK_FORMAT_R14X2G14X2_UINT_2PACK16_ARM:
            break;
        case VK_FORMAT_R14X2G14X2B14X2A14X2_UINT_4PACK16_ARM:
            break;
        case VK_FORMAT_R14X2_UNORM_PACK16_ARM:
            break;
        case VK_FORMAT_R14X2G14X2_UNORM_2PACK16_ARM:
            break;
        case VK_FORMAT_R14X2G14X2B14X2A14X2_UNORM_4PACK16_ARM:
            break;
        case VK_FORMAT_G14X2_B14X2R14X2_2PLANE_420_UNORM_3PACK16_ARM:
            break;
        case VK_FORMAT_G14X2_B14X2R14X2_2PLANE_422_UNORM_3PACK16_ARM:
            break;
        case VK_FORMAT_MAX_ENUM:
            break;
        }

        assert( false );
        return ResourceFormat::Unknown;
    }

    VkMemoryPropertyFlags VulkanFlagConverter::ConvertToMemoryPropertyFlags( ResourceAccess resourceAccess )
    {
        if ( HasAnyFlags( resourceAccess, ResourceAccess::CpuRead ) )
        {
            return VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT
                | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
                | VK_MEMORY_PROPERTY_HOST_CACHED_BIT;
        }

        if ( HasAnyFlags( resourceAccess, ResourceAccess::CpuWrite ) )
        {
            return VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT
                | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
        }

        return VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    }

    VkPipelineStageFlags2 VulkanFlagConverter::ConvertToPipelineStageFlags2( ResourceState resourceState )
    {
        VkPipelineStageFlags2 vkPipelineStageFlags2 = VK_PIPELINE_STAGE_2_NONE;

        if ( HasAnyFlags( resourceState, ResourceState::RenderTarget ) )
        {
            vkPipelineStageFlags2 |= VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        }

        if ( HasAnyFlags( resourceState, ResourceState::DepthWrite | ResourceState::DepthRead ) )
        {
            vkPipelineStageFlags2 |= ( VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT );
        }

        if ( HasAnyFlags( resourceState, ResourceState::CopySource ) )
        {
            vkPipelineStageFlags2 |= VK_PIPELINE_STAGE_2_TRANSFER_BIT;
        }

        if ( HasAnyFlags( resourceState, ResourceState::CopyDest ) )
        {
            vkPipelineStageFlags2 |= VK_PIPELINE_STAGE_2_TRANSFER_BIT;
        }

        if ( HasAnyFlags( resourceState, ResourceState::Present ) )
        {
            return VK_PIPELINE_STAGE_2_NONE;
        }

        return vkPipelineStageFlags2;
    }

    VkAccessFlags2 VulkanFlagConverter::ConvertToAccessFlags2( ResourceState resourceState )
    {
        VkAccessFlags2 vkAccessFlags2 = VK_ACCESS_2_NONE;

        if ( HasAnyFlags( resourceState, ResourceState::RenderTarget ) )
        {
            vkAccessFlags2 |= VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
        }

        if ( HasAnyFlags( resourceState, ResourceState::DepthWrite ) )
        {
            vkAccessFlags2 |= ( VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT );
        }

        if ( HasAnyFlags( resourceState, ResourceState::DepthRead ) )
        {
            vkAccessFlags2 |= VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
        }

        if ( HasAnyFlags( resourceState, ResourceState::CopySource ) )
        {
            vkAccessFlags2 |= VK_ACCESS_2_TRANSFER_READ_BIT;
        }

        if ( HasAnyFlags( resourceState, ResourceState::CopyDest ) )
        {
            vkAccessFlags2 |= VK_ACCESS_2_TRANSFER_WRITE_BIT;
        }

        if ( HasAnyFlags( resourceState, ResourceState::Present ) )
        {
            return VK_ACCESS_2_NONE;
        }

        return vkAccessFlags2;
    }

    VkImageLayout VulkanFlagConverter::ConvertToImageLayout( ResourceState resourceState )
    {
        VkImageLayout vkImageLayout = VK_IMAGE_LAYOUT_UNDEFINED;

        if ( HasAnyFlags( resourceState, ResourceState::RenderTarget ) )
        {
            return VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        }

        if ( HasAnyFlags( resourceState, ResourceState::UnorderedAccess ) )
        {
            return VK_IMAGE_LAYOUT_GENERAL;
        }

        if ( HasAnyFlags( resourceState, ResourceState::DepthWrite | ResourceState::DepthRead ) )
        {
            return VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        }

        if ( HasAnyFlags( resourceState, ResourceState::NonPixelShaderResource | ResourceState::PixelShaderResource ) )
        {
            return VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        }

        if ( HasAnyFlags( resourceState, ResourceState::CopySource ) )
        {
            return VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        }

        if ( HasAnyFlags( resourceState, ResourceState::CopyDest ) )
        {
            return VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        }

        if ( HasAnyFlags( resourceState, ResourceState::Present ) )
        {
            return VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        }

        return vkImageLayout;
    }

    VkImageAspectFlags VulkanFlagConverter::ConvertToImageAspectFlags( ResourceState resourceState )
    {
        VkImageAspectFlags vkImageAspectFlags = VK_IMAGE_ASPECT_COLOR_BIT;

        if ( HasAnyFlags( resourceState, ResourceState::DepthRead | ResourceState::DepthWrite ) )
        {
            // TODO
            return VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
        }

        return vkImageAspectFlags;
    }

    VkPolygonMode VulkanFlagConverter::ConvertToPolygonMode( FillMode fillMode )
    {
        switch ( fillMode )
        {
        case FillMode::Wireframe:
            return VK_POLYGON_MODE_LINE;
        case FillMode::Solid:
            return VK_POLYGON_MODE_FILL;
        default:
            assert( false );
            return VK_POLYGON_MODE_LINE;
        }
    }

    VkCullModeFlags VulkanFlagConverter::ConvertToCullMode( CullMode cullMode )
    {
        switch ( cullMode )
        {
        case CullMode::None:
            return VK_CULL_MODE_NONE;
        case CullMode::Front:
            return VK_CULL_MODE_FRONT_BIT;
        case CullMode::Back:
            return VK_CULL_MODE_BACK_BIT;
        default:
            assert( false );
            return VK_CULL_MODE_NONE;
        }
    }

    VkCompareOp VulkanFlagConverter::ConvertToCompareOp( ComparisonFunc comparisonFunc )
    {
        switch ( comparisonFunc )
        {
        case ComparisonFunc::Never:
            return VK_COMPARE_OP_NEVER;
        case ComparisonFunc::Less:
            return VK_COMPARE_OP_LESS;
        case ComparisonFunc::Equal:
            return VK_COMPARE_OP_EQUAL;
        case ComparisonFunc::LessEqual:
            return VK_COMPARE_OP_LESS_OR_EQUAL;
        case ComparisonFunc::Greater:
            return VK_COMPARE_OP_GREATER;
        case ComparisonFunc::NotEqual:
            return VK_COMPARE_OP_NOT_EQUAL;
        case ComparisonFunc::GreaterEqual:
            return VK_COMPARE_OP_GREATER_OR_EQUAL;
        case ComparisonFunc::Always:
            return VK_COMPARE_OP_ALWAYS;
        default:
            assert( false );
            return VK_COMPARE_OP_NEVER;
        }
    }

    VkStencilOp VulkanFlagConverter::ConvertToStencilOp( StencilOp stencilOp )
    {
        switch ( stencilOp )
        {
        case StencilOp::Keep:
            return VK_STENCIL_OP_KEEP;
        case StencilOp::Zero:
            return VK_STENCIL_OP_ZERO;
        case StencilOp::Replace:
            return VK_STENCIL_OP_REPLACE;
        case StencilOp::IncrSat:
            return VK_STENCIL_OP_INCREMENT_AND_CLAMP;
        case StencilOp::DecrSat:
            return VK_STENCIL_OP_DECREMENT_AND_CLAMP;
        case StencilOp::Invert:
            return VK_STENCIL_OP_INVERT;
        case StencilOp::Incr:
            return VK_STENCIL_OP_INCREMENT_AND_WRAP;
        case StencilOp::Decr:
            return VK_STENCIL_OP_DECREMENT_AND_WRAP;
        default:
            assert( false );
            return VK_STENCIL_OP_KEEP;
        }
    }

    VkBlendFactor VulkanFlagConverter::ConvertToBlend( Blend blend )
    {
        switch ( blend )
        {
        case Blend::Zero:
            return VK_BLEND_FACTOR_ZERO;
        case Blend::One:
            return VK_BLEND_FACTOR_ONE;
        case Blend::SrcColor:
            return VK_BLEND_FACTOR_SRC_COLOR;
        case Blend::InvSrcColor:
            return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
        case Blend::SrcAlpha:
            return VK_BLEND_FACTOR_SRC_ALPHA;
        case Blend::InvSrcAlpha:
            return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        case Blend::DestAlpha:
            return VK_BLEND_FACTOR_DST_ALPHA;
        case Blend::InvDestAlpha:
            return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
        case Blend::DestColor:
            return VK_BLEND_FACTOR_DST_COLOR;
        case Blend::InvDestColor:
            return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
        case Blend::SrcAlphaSat:
            return VK_BLEND_FACTOR_SRC_ALPHA_SATURATE;
        case Blend::BlendFactor:
            return VK_BLEND_FACTOR_CONSTANT_COLOR;
        case Blend::InvBlendFactor:
            return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
        case Blend::Src1Color:
            return VK_BLEND_FACTOR_SRC1_COLOR;
        case Blend::InvSrc1Color:
            return VK_BLEND_FACTOR_ONE_MINUS_SRC1_COLOR;
        case Blend::Src1Alpha:
            return VK_BLEND_FACTOR_SRC1_ALPHA;
        case Blend::InvSrc1Alpha:
            return VK_BLEND_FACTOR_ONE_MINUS_SRC1_ALPHA;
        default:
            assert( false );
            return VK_BLEND_FACTOR_ZERO;
        }
    }

    VkBlendOp VulkanFlagConverter::ConvertToBlendOp( BlendOp blendOp )
    {
        switch ( blendOp )
        {
        case BlendOp::Add:
            return VK_BLEND_OP_ADD;
        case BlendOp::Subtract:
            return VK_BLEND_OP_SUBTRACT;
        case BlendOp::ReverseSubtract:
            return VK_BLEND_OP_REVERSE_SUBTRACT;
        case BlendOp::Min:
            return VK_BLEND_OP_MIN;
        case BlendOp::Max:
            return VK_BLEND_OP_MAX;
        default:
            assert( false );
            return VK_BLEND_OP_ADD;
        }
    }

    VkColorComponentFlags VulkanFlagConverter::ConvertToColorComponent( ColorWriteEnable colorWriteEnable )
    {
        VkColorComponentFlags flags = 0;

        if ( HasAnyFlags( colorWriteEnable, ColorWriteEnable::Red ) )
        {
            flags |= VK_COLOR_COMPONENT_R_BIT;
        }

        if ( HasAnyFlags( colorWriteEnable, ColorWriteEnable::Green ) )
        {
            flags |= VK_COLOR_COMPONENT_G_BIT;
        }

        if ( HasAnyFlags( colorWriteEnable, ColorWriteEnable::Blue ) )
        {
            flags |= VK_COLOR_COMPONENT_B_BIT;
        }

        if ( HasAnyFlags( colorWriteEnable, ColorWriteEnable::Alpha ) )
        {
            flags |= VK_COLOR_COMPONENT_A_BIT;
        }

        return flags;
    }

    VkFilter VulkanFlagConverter::ConvertToMagFilter( TextureFilter filter )
    {
        if ( HasAnyFlags( filter, TextureFilter::MagLinear ) )
        {
            return VK_FILTER_LINEAR;
        }

        return VK_FILTER_NEAREST;
    }

    VkFilter VulkanFlagConverter::ConvertToMinFilter( TextureFilter filter )
    {
        if ( HasAnyFlags( filter, TextureFilter::MinLinear ) )
        {
            return VK_FILTER_LINEAR;
        }

        return VK_FILTER_NEAREST;
    }

    VkSamplerMipmapMode VulkanFlagConverter::ConvertToMipmapMode( TextureFilter filter )
    {
        if ( HasAnyFlags( filter, TextureFilter::MipLinear ) )
        {
            return VK_SAMPLER_MIPMAP_MODE_LINEAR;
        }

        return VK_SAMPLER_MIPMAP_MODE_NEAREST;
    }

    VkSamplerAddressMode VulkanFlagConverter::ConvertToAddressMode( TextureAddressMode addressMode )
    {
        switch ( addressMode )
        {
        case TextureAddressMode::Wrap:
            return VK_SAMPLER_ADDRESS_MODE_REPEAT;
        case TextureAddressMode::Mirror:
            return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
        case TextureAddressMode::Clamp:
            return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        case TextureAddressMode::Border:
            return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER;
        case TextureAddressMode::MirrorOnce:
            return VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE;
        default:
            assert( false );
            return VK_SAMPLER_ADDRESS_MODE_REPEAT;
        }
    }

    VkPrimitiveTopology VulkanFlagConverter::ConvertToPrimitiveTopology( ResourcePrimitive primitive )
    {
        switch ( primitive )
        {
        case ResourcePrimitive::Undefined:
            return VK_PRIMITIVE_TOPOLOGY_MAX_ENUM;
        case ResourcePrimitive::Pointlist:
            return VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
        case ResourcePrimitive::Linelist:
            return VK_PRIMITIVE_TOPOLOGY_LINE_LIST;
        case ResourcePrimitive::Linestrip:
            return VK_PRIMITIVE_TOPOLOGY_LINE_STRIP;
        case ResourcePrimitive::Trianglelist:
            return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        case ResourcePrimitive::TriangleStrip:
            return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
        case ResourcePrimitive::LinelistAdj:
            return VK_PRIMITIVE_TOPOLOGY_LINE_LIST_WITH_ADJACENCY;
        case ResourcePrimitive::LinestripAdj:
            return VK_PRIMITIVE_TOPOLOGY_LINE_STRIP_WITH_ADJACENCY;
        case ResourcePrimitive::TrianglelistAdj:
            return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST_WITH_ADJACENCY;
        case ResourcePrimitive::TriangleStripAdj:
            return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP_WITH_ADJACENCY;
        case ResourcePrimitive::ControlPointPatchlist1:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist2:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist3:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist4:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist5:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist6:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist7:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist8:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist9:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist10:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist11:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist12:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist13:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist14:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist15:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist16:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist17:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist18:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist19:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist20:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist21:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist22:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist23:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist24:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist25:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist26:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist27:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist28:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist29:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist30:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist31:
            [[fallthrough]];
        case ResourcePrimitive::ControlPointPatchlist32:
            return VK_PRIMITIVE_TOPOLOGY_PATCH_LIST;
        default:
            assert( false );
            return VK_PRIMITIVE_TOPOLOGY_MAX_ENUM;
        }
    }

    VkShaderStageFlags VulkanFlagConverter::ConvertToShaderStage( ShaderType shaderType )
    {
        switch ( shaderType )
        {
        case ShaderType::Vertex:
            return VK_SHADER_STAGE_VERTEX_BIT;
        case ShaderType::Hull:
            return VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
        case ShaderType::Domain:
            return VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
        case ShaderType::Geometry:
            return VK_SHADER_STAGE_GEOMETRY_BIT;
        case ShaderType::Pixel:
            return VK_SHADER_STAGE_FRAGMENT_BIT;
        case ShaderType::Compute:
            return VK_SHADER_STAGE_COMPUTE_BIT;
        case ShaderType::Mesh:
            return VK_SHADER_STAGE_MESH_BIT_EXT;
        case ShaderType::Amplification:
            return VK_SHADER_STAGE_TASK_BIT_EXT;
        case ShaderType::RayGen:
            [[fallthrough]];
        case ShaderType::Intersection:
            [[fallthrough]];
        case ShaderType::AnyHit:
            [[fallthrough]];
        case ShaderType::ClosestHit:
            [[fallthrough]];
        case ShaderType::Miss:
            [[fallthrough]];
        case ShaderType::Callable:
            return VK_SHADER_STAGE_ALL;
        default:
            assert( false );
            return VK_SHADER_STAGE_ALL;
        }
    }

    VkDescriptorType VulkanFlagConverter::ConvertToDescriptorType( ShaderParameterType parameterType, ShaderParameterAccess parameterAccess )
    {
        if ( parameterType == ShaderParameterType::ConstantBuffer )
        {
            return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        }
        else if ( parameterType == ShaderParameterType::Texture )
        {
            if ( parameterAccess == ShaderParameterAccess::ReadOnly )
            {
                return VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
            }
            else if ( parameterAccess == ShaderParameterAccess::ReadWrite )
            {
                return VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
            }

            assert( false && "Invalid parameter access" );
        }
        else if ( parameterType == ShaderParameterType::Buffer )
        {
            return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        }
        else if ( parameterType == ShaderParameterType::TexelBuffer )
        {
            if ( parameterAccess == ShaderParameterAccess::ReadOnly )
            {
                return VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER;
            }
            else if ( parameterAccess == ShaderParameterAccess::ReadWrite )
            {
                return VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER;
            }

            assert( false && "Invalid parameter access" );
        }
        else if ( parameterType == ShaderParameterType::Sampler )
        {
            return VK_DESCRIPTOR_TYPE_SAMPLER;
        }

        assert( false && "Invalid parameter type" );
        return VK_DESCRIPTOR_TYPE_MAX_ENUM;
    }
}
