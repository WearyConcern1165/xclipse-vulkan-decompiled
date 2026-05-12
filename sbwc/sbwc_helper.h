/*
 * sbwc_helper.h - Samsung Buffer Width Compression Helper
 * Reverse-engineered from vulkan.samsung.so
 *
 * SBWC (Samsung Bandwidth Compression) is a lossy/lossless compression
 * format used for video buffers (YUV) in Samsung Exynos SoCs.
 * 
 * The Vulkan driver needs to handle SBWC buffers when they're imported
 * via AHardwareBuffer from the camera/video pipeline.
 */

#ifndef SBWC_HELPER_H
#define SBWC_HELPER_H

#include <stdint.h>
#include <stddef.h>
#include <cutils/native_handle.h>

/* SBWC format IDs (from binary string analysis) */
typedef enum SbwcFormat {
    SBWC_FORMAT_NONE = 0,
    /* NV12 variants */
    SBWC_FORMAT_NV12_8BIT      = 0x100,
    SBWC_FORMAT_NV12_10BIT     = 0x101,
    /* NV21 variants */
    SBWC_FORMAT_NV21_8BIT      = 0x200,
    SBWC_FORMAT_NV21_10BIT     = 0x201,
    /* YV12 */
    SBWC_FORMAT_YV12_8BIT      = 0x300,
    /* P010 */
    SBWC_FORMAT_P010           = 0x400,
    /* Lossy compression modes */
    SBWC_FORMAT_NV12_8BIT_L50  = 0x500,  /* 50% compression */
    SBWC_FORMAT_NV12_8BIT_L75  = 0x501,  /* 75% compression */
    SBWC_FORMAT_NV12_10BIT_L40 = 0x510,  /* 40% compression */
    SBWC_FORMAT_NV12_10BIT_L60 = 0x511,  /* 60% compression */
    SBWC_FORMAT_NV12_10BIT_L80 = 0x512,  /* 80% compression */
} SbwcFormat;

/*
 * SBWCHelper class (from binary analysis)
 * 
 * String references:
 *   "SBWCHelper::isSBWCEnabled"
 *   "SBWCHelper::getSBWCFormat"
 *   "SBWCHelper::getSBWCSize"
 */

typedef struct SBWCHelper {
    int       enabled;
    uint32_t  format;
    uint32_t  width;
    uint32_t  height;
    size_t    lumaSize;
    size_t    chromaSize;
    size_t    headerSize;
    size_t    payloadSize;
} SBWCHelper;

/* Check if a buffer uses SBWC compression */
int SBWCHelper_isSBWCEnabled(const native_handle_t* handle);

/* Get SBWC format from buffer metadata */
SbwcFormat SBWCHelper_getSBWCFormat(const native_handle_t* handle);

/* Get total size including header and payload */
size_t SBWCHelper_getSBWCSize(uint32_t format, uint32_t width, uint32_t height);

/* Get Y-plane stride for SBWC buffer */
size_t SBWCHelper_getYStride(uint32_t format, uint32_t width);

/* Get UV-plane stride for SBWC buffer */
size_t SBWCHelper_getUVStride(uint32_t format, uint32_t width);

/* Calculate header offset for a given plane */
size_t SBWCHelper_getHeaderOffset(uint32_t format, uint32_t width,
                                   uint32_t height, int plane);

/* Calculate payload offset for a given plane */
size_t SBWCHelper_getPayloadOffset(uint32_t format, uint32_t width,
                                    uint32_t height, int plane);

#endif /* SBWC_HELPER_H */
