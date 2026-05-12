/*
 * vk_formats.h - Complete Vulkan Format Table (reconstructed)
 * Reverse-engineered from vulkan.samsung.so
 *
 * Samsung's driver supports 221 Vulkan formats but DISABLES
 * BCn texture compression formats (BC4-BC7) even though the
 * Xclipse RDNA2 GPU hardware supports them.
 *
 * This is a software-imposed limitation by Samsung, NOT a hardware one.
 */

#ifndef VK_FORMATS_H
#define VK_FORMATS_H

#include <vulkan/vulkan.h>

/*
 * Format table from assert message:
 * "FormatPropertiesTable::GetFormatFlags: invalid formatId (formatId:221)"
 * This tells us there are exactly 221 format entries.
 */
#define SGPU_FORMAT_TABLE_SIZE 221

typedef struct FormatInfo {
    VkFormat        vkFormat;
    uint32_t        palFormat;      /* PAL internal format code */
    uint32_t        capabilities;   /* Feature flags bitmask */
    uint32_t        isSupported;    /* 1 = enabled by Samsung */
    const char*     name;
} FormatInfo;

/* Capability flags */
#define FMT_CAP_SAMPLED        (1 << 0)
#define FMT_CAP_STORAGE        (1 << 1)
#define FMT_CAP_RENDER_TARGET  (1 << 2)
#define FMT_CAP_DEPTH_STENCIL  (1 << 3)
#define FMT_CAP_BLIT_SRC       (1 << 4)
#define FMT_CAP_BLIT_DST       (1 << 5)
#define FMT_CAP_LINEAR_TILING  (1 << 6)
#define FMT_CAP_OPTIMAL_TILING (1 << 7)
#define FMT_CAP_TRANSFER       (1 << 8)
#define FMT_CAP_ATOMIC         (1 << 9)

/* ===================================================================
 * BCn Compressed Texture Formats — DISABLED BY SAMSUNG
 * 
 * The Xclipse GPU (RDNA2) hardware fully supports these formats.
 * Samsung disabled them in the format properties table.
 * 
 * Evidence from binary:
 * - The format enum entries exist (BC1_RGB through BC7)
 * - The format property table has entries for them
 * - The capability flags are set to 0 (disabled)
 * - On standard RDNA2 AMD drivers, these formats report full support
 * =================================================================== */

/* BC1 - 4:1 compression, RGB with optional 1-bit alpha */
/* Hardware support: YES | Samsung driver: YES (basic) */
#define FMT_BC1_RGB_UNORM       VK_FORMAT_BC1_RGB_UNORM_BLOCK        /* 131 */
#define FMT_BC1_RGB_SRGB        VK_FORMAT_BC1_RGB_SRGB_BLOCK         /* 132 */
#define FMT_BC1_RGBA_UNORM      VK_FORMAT_BC1_RGBA_UNORM_BLOCK       /* 133 */
#define FMT_BC1_RGBA_SRGB       VK_FORMAT_BC1_RGBA_SRGB_BLOCK        /* 134 */

/* BC2 - 4:1 compression, RGBA with explicit alpha */
/* Hardware support: YES | Samsung driver: YES (basic) */
#define FMT_BC2_UNORM           VK_FORMAT_BC2_UNORM_BLOCK             /* 135 */
#define FMT_BC2_SRGB            VK_FORMAT_BC2_SRGB_BLOCK              /* 136 */

/* BC3 - 4:1 compression, RGBA with interpolated alpha */
/* Hardware support: YES | Samsung driver: YES (basic) */
#define FMT_BC3_UNORM           VK_FORMAT_BC3_UNORM_BLOCK             /* 137 */
#define FMT_BC3_SRGB            VK_FORMAT_BC3_SRGB_BLOCK              /* 138 */

/* *** SAMSUNG DISABLES THESE *** */

/* BC4 - 2:1 compression, single channel (R) */
/* Hardware support: YES | Samsung driver: DISABLED */
#define FMT_BC4_UNORM           VK_FORMAT_BC4_UNORM_BLOCK             /* 139 */
#define FMT_BC4_SNORM           VK_FORMAT_BC4_SNORM_BLOCK             /* 140 */

/* BC5 - 2:1 compression, two channels (RG) */
/* Hardware support: YES | Samsung driver: DISABLED */
#define FMT_BC5_UNORM           VK_FORMAT_BC5_UNORM_BLOCK             /* 141 */
#define FMT_BC5_SNORM           VK_FORMAT_BC5_SNORM_BLOCK             /* 142 */

/* BC6H - HDR compression, 16-bit float RGB */
/* Hardware support: YES | Samsung driver: DISABLED */
#define FMT_BC6H_UFLOAT         VK_FORMAT_BC6H_UFLOAT_BLOCK          /* 143 */
#define FMT_BC6H_SFLOAT         VK_FORMAT_BC6H_SFLOAT_BLOCK          /* 144 */

/* BC7 - High quality RGBA compression */
/* Hardware support: YES | Samsung driver: DISABLED */
#define FMT_BC7_UNORM           VK_FORMAT_BC7_UNORM_BLOCK             /* 145 */
#define FMT_BC7_SRGB            VK_FORMAT_BC7_SRGB_BLOCK              /* 146 */

/* ===================================================================
 * TO RE-ENABLE BCn FORMATS:
 * 
 * Method 1: Vulkan Layer (recommended)
 *   Intercept vkGetPhysicalDeviceFormatProperties() and
 *   vkGetPhysicalDeviceFormatProperties2() to return 
 *   VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT |
 *   VK_FORMAT_FEATURE_BLIT_SRC_BIT |
 *   VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT |
 *   VK_FORMAT_FEATURE_TRANSFER_SRC_BIT |
 *   VK_FORMAT_FEATURE_TRANSFER_DST_BIT
 *   for formats BC4-BC7.
 *
 * Method 2: Binary patch
 *   Locate the format properties table in the .rodata section
 *   and modify the capability flags for formats 139-146.
 * =================================================================== */

/* Full format flags that RDNA2 hardware supports for BCn */
#define BCN_FULL_FEATURES ( \
    VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT | \
    VK_FORMAT_FEATURE_BLIT_SRC_BIT | \
    VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT | \
    VK_FORMAT_FEATURE_TRANSFER_SRC_BIT | \
    VK_FORMAT_FEATURE_TRANSFER_DST_BIT \
)

#endif /* VK_FORMATS_H */
