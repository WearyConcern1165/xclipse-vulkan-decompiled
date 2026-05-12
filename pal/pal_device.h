/*
 * pal_device.h - PAL Device Layer (reconstructed)
 * Reverse-engineered from vulkan.samsung.so
 *
 * Sources referenced in binary:
 *   device.cpp, gfxDevice.cpp, linuxDevice.cpp
 *   gpuMemory.cpp, linuxGpuMemory.cpp
 *   queue.cpp, linuxQueue.cpp
 *   image.cpp
 *
 * The PAL (Platform Abstraction Layer) is AMD's hardware abstraction
 * used by Samsung for the Xclipse GPU driver.
 */

#ifndef PAL_DEVICE_H
#define PAL_DEVICE_H

#include <stdint.h>
#include <stddef.h>

/* Result codes (from PAL) */
typedef enum PalResult {
    PAL_RESULT_SUCCESS = 0,
    PAL_RESULT_ERROR_UNKNOWN = -1,
    PAL_RESULT_ERROR_OUT_OF_MEMORY = -2,
    PAL_RESULT_ERROR_INVALID_VALUE = -3,
    PAL_RESULT_ERROR_UNAVAILABLE = -4,
    PAL_RESULT_NOT_READY = 1,
    PAL_RESULT_TIMEOUT = 2,
} PalResult;

/* GfxIp levels (from PAL enum) */
typedef enum GfxIpLevel {
    GfxIpLevel_None    = 0,
    GfxIpLevel_GfxIp10_1 = 0x0A01,  /* RDNA1: Navi10/12/14 */
    GfxIpLevel_GfxIp10_3 = 0x0A03,  /* RDNA2: Navi21-24, Xclipse 920 */
    GfxIpLevel_GfxIp11_0 = 0x0B00,  /* RDNA3: Navi31-33 */
    GfxIpLevel_GfxIp11_5 = 0x0B05,  /* RDNA3.5: Strix */
    GfxIpLevel_GfxIp12   = 0x0C00,  /* RDNA4: Navi48 */
    /* Samsung-specific (not in open-source PAL): */
    GfxIpLevel_GfxIp40_1 = 0x2801,  /* Xclipse 920 (S23 Exynos) */
    GfxIpLevel_GfxIp40_2 = 0x2802,  /* Xclipse 930 */
    GfxIpLevel_GfxIp40_3 = 0x2803,  /* Xclipse 940 (S24 Exynos) */
    GfxIpLevel_GfxIp40_4 = 0x2804,  /* Future */
    GfxIpLevel_GfxIp40_5 = 0x2805,  /* Future */
} GfxIpLevel;

/* ===================================================================
 * Pal::Device
 * String: "Result Pal::Device::HwlInit()"
 * =================================================================== */

typedef struct PalDevice PalDevice;

/* "Result Pal::Device::HwlInit()" */
PalResult PalDevice_HwlInit(PalDevice* pDevice);

/* "virtual Result Pal::Device::CreateGpuMemory(...)" */
PalResult PalDevice_CreateGpuMemory(
    PalDevice* pDevice,
    const void* pCreateInfo,
    void* pPlacementAddr,
    void** ppGpuMemory);

/* "Result Pal::Device::CreateInternalCmdAllocator(...)" */
PalResult PalDevice_CreateInternalCmdAllocator(
    PalDevice* pDevice,
    const void* pCreateInfo,
    void** ppCmdAllocator);

/* "Result Pal::Device::CreateInternalGpuMemory(...)" */
PalResult PalDevice_CreateInternalGpuMemory(
    PalDevice* pDevice,
    const void* pCreateInfo,
    const void* pInternalInfo,
    void** ppGpuMemory);

/* "virtual Result Pal::Device::WaitForFences(...)" */
PalResult PalDevice_WaitForFences(
    const PalDevice* pDevice,
    uint32_t fenceCount,
    const void* const* ppFences,
    int waitAll,
    uint64_t timeout);

/* "virtual size_t Pal::Device::GetQueueSize(...)" */
size_t PalDevice_GetQueueSize(
    const PalDevice* pDevice,
    const void* pCreateInfo,
    PalResult* pResult);

/* ===================================================================
 * Pal::Linux::OsDevice
 * String: "virtual Result Pal::Linux::OsDevice::Init(const HwIpLevel&)"
 * =================================================================== */

typedef struct PalLinuxOsDevice PalLinuxOsDevice;

/* "virtual Result Pal::Linux::OsDevice::Init(const HwIpLevel&)" */
PalResult PalLinuxOsDevice_Init(PalLinuxOsDevice* pDevice, GfxIpLevel hwIpLevel);

/* "Result Pal::Linux::OsDevice::ImportBuffer(...)" */
PalResult PalLinuxOsDevice_ImportBuffer(
    const PalLinuxOsDevice* pDevice,
    int type,
    uint32_t handle,
    void* pResult);

/* "virtual Result Pal::Linux::OsDevice::CreateFence(...)" */
PalResult PalLinuxOsDevice_CreateFence(
    const PalLinuxOsDevice* pDevice,
    const void* pCreateInfo,
    void* pPlacementAddr,
    void** ppFence);

/* "virtual Result Pal::Linux::OsDevice::CreateInternalImage(...)" */
PalResult PalLinuxOsDevice_CreateInternalImage(
    PalLinuxOsDevice* pDevice,
    const void* pCreateInfo,
    const void* pInternalInfo,
    void* pPlacementAddr,
    void** ppImage);

/* "void Pal::Linux::OsDevice::DumpFeaturesToTrace()" */
void PalLinuxOsDevice_DumpFeaturesToTrace(PalLinuxOsDevice* pDevice);

/* ===================================================================
 * Pal::Linux::OsQueue
 * String: "Result Pal::Linux::OsQueue::SubmitIbsRaw(...)"
 * =================================================================== */

typedef struct PalLinuxOsQueue PalLinuxOsQueue;

/* "Result Pal::Linux::OsQueue::SubmitIbsRaw(...)" */
PalResult PalLinuxOsQueue_SubmitIbsRaw(
    PalLinuxOsQueue* pQueue,
    const void* pSubmitInfo);

/* "virtual Result Pal::Linux::OsQueue::OsWaitIdle()" */
PalResult PalLinuxOsQueue_OsWaitIdle(PalLinuxOsQueue* pQueue);

/* ===================================================================
 * Pal::Linux::VamMgr (Virtual Address Manager)
 * String: "Result Pal::Linux::VamMgr::AllocateVaRange(...)"
 * =================================================================== */

PalResult PalLinuxVamMgr_AllocateVaRange(
    void* pVamMgr,
    const void* pDevice,
    int partition,
    uint64_t size,
    uint64_t alignment);

/* ===================================================================
 * Pal::CreatePlatform
 * String: "Result Pal::CreatePlatform(...)"
 * =================================================================== */

PalResult Pal_CreatePlatform(
    const void* pCreateInfo,
    void* pPlacementAddr,
    void** ppPlatform);

/* ===================================================================
 * Pal::Linux::InitMemoryProperties
 * String: "Result Pal::Linux::InitMemoryProperties(...)"
 * =================================================================== */

PalResult PalLinux_InitMemoryProperties(
    void* pDevice,
    void* pMemProps,
    const void* pDeviceInfo);

/* ===================================================================
 * Pal::MGfx (Mobile Graphics) Hardware Layer
 * =================================================================== */

/* "uint16 Pal::MGfx::HwDevice::GetBaseUserDataReg(HwShaderStage)" */
uint16_t PalMGfx_GetBaseUserDataReg(void* pDevice, int stage);

/* "virtual Result Pal::MGfx::HwDevice::CreateQueueContext(...)" */
PalResult PalMGfx_CreateQueueContext(
    void* pDevice,
    const void* pCreateInfo,
    void* pEngine,
    void* pPlacementAddr,
    void** ppQueueContext);

/* "virtual Result Pal::MGfx::ShaderRing::AllocateGpuMemory(...)" */
PalResult PalMGfx_ShaderRing_AllocateGpuMemory(
    void* pShaderRing,
    uint64_t memorySizeBytes,
    void* pDeferredMem);

#endif /* PAL_DEVICE_H */
