/*
 * vk_device.c - Physical Device Enumeration (reconstructed)
 * Reverse-engineered from vulkan.samsung.so
 *
 * Source paths (from binary):
 *   ../../../drivers/xgl/icd/api/vk_device.cpp
 *   ../../../drivers/xgl/icd/api/vk_physical_device.cpp
 *   ../../../drivers/xgl/icd/api/vk_physical_device_manager.cpp
 */

#include <vulkan/vulkan.h>
#include <string.h>

/* ===================================================================
 * Physical Device Properties
 * These values come from the actual device reports.
 * =================================================================== */

/*
 * The driver reports these through vkGetPhysicalDeviceProperties:
 *   - vendorID:   0x1002 (AMD)
 *   - deviceName: "Samsung Xclipse 920" (or 940, etc.)
 *   
 * Samsung sets vendorID to AMD (0x1002) confirming the GPU is AMD RDNA.
 */

/* Vulkan API version supported by the driver */
/* From VK_API_VERSION strings found in binary */
#define SAMSUNG_VK_API_VERSION_1_0  VK_MAKE_API_VERSION(0, 1, 0, 0)
#define SAMSUNG_VK_API_VERSION_1_1  VK_MAKE_API_VERSION(0, 1, 1, 0)
#define SAMSUNG_VK_API_VERSION_1_2  VK_MAKE_API_VERSION(0, 1, 2, 0)
#define SAMSUNG_VK_API_VERSION_1_3  VK_MAKE_API_VERSION(0, 1, 3, 0)

/* Maximum Vulkan API version this driver supports */
#define SAMSUNG_MAX_VK_API_VERSION  SAMSUNG_VK_API_VERSION_1_3

/* Vendor and Device IDs */
#define VENDOR_ID_AMD             0x1002
#define DEVICE_ID_XCLIPSE_920     0x73A0  /* estimated from device ID patterns */

/* ===================================================================
 * Device Extensions (from binary strings)
 * =================================================================== */
static const char* g_deviceExtensions[] = {
    /* Core transfer/sync */
    "VK_KHR_swapchain",
    "VK_KHR_timeline_semaphore",
    "VK_KHR_synchronization2",
    "VK_KHR_dynamic_rendering",
    
    /* Memory */
    "VK_KHR_external_memory",
    "VK_KHR_external_memory_fd",
    "VK_KHR_external_fence",
    "VK_KHR_external_fence_fd",
    "VK_KHR_external_semaphore",
    "VK_KHR_external_semaphore_fd",
    "VK_KHR_bind_memory2",
    "VK_KHR_dedicated_allocation",
    "VK_KHR_get_memory_requirements2",
    "VK_KHR_buffer_device_address",
    
    /* Android specific */
    "VK_ANDROID_external_memory_android_hardware_buffer",
    "VK_ANDROID_external_format_resolve",
    "VK_KHR_android_surface",
    
    /* Rendering features */
    "VK_KHR_multiview",
    "VK_KHR_depth_stencil_resolve",
    "VK_KHR_create_renderpass2",
    "VK_KHR_maintenance1",
    "VK_KHR_maintenance2",
    "VK_KHR_maintenance3",
    "VK_KHR_maintenance4",
    "VK_KHR_maintenance5",
    "VK_KHR_maintenance6",
    
    /* Descriptors */
    "VK_KHR_descriptor_update_template",
    "VK_KHR_push_descriptor",
    "VK_EXT_descriptor_indexing",
    
    /* Shader features */
    "VK_KHR_shader_float16_int8",
    "VK_KHR_shader_float_controls",
    "VK_KHR_shader_subgroup_extended_types",
    "VK_KHR_spirv_1_4",
    "VK_KHR_16bit_storage",
    "VK_KHR_8bit_storage",
    "VK_KHR_storage_buffer_storage_class",
    "VK_KHR_variable_pointers",
    "VK_KHR_shader_non_semantic_info",
    "VK_KHR_shader_integer_dot_product",
    "VK_KHR_shader_terminate_invocation",
    "VK_KHR_zero_initialize_workgroup_memory",
    
    /* Pipeline */
    "VK_KHR_pipeline_library",
    "VK_EXT_graphics_pipeline_library",
    "VK_KHR_pipeline_executable_properties",
    
    /* Other features */
    "VK_EXT_image_drm_format_modifier",
    "VK_EXT_queue_family_foreign",
    "VK_EXT_private_data",
    "VK_EXT_custom_border_color",
    "VK_EXT_line_rasterization",
    "VK_EXT_load_store_op_none",
    "VK_EXT_image_robustness",
    "VK_EXT_global_priority",
    "VK_EXT_scalar_block_layout",
    "VK_EXT_subgroup_size_control",
    "VK_EXT_tooling_info",
    "VK_EXT_inline_uniform_block",
    "VK_EXT_primitive_topology_list_restart",
    "VK_EXT_provoking_vertex",
    
    /* Ray tracing (conditionally enabled) */
    "VK_KHR_acceleration_structure",
    "VK_KHR_ray_tracing_pipeline",
    "VK_KHR_ray_query",
    "VK_KHR_deferred_host_operations",
    
    /* Samsung-specific / vendor extensions */
    "VK_EXT_blend_operation_advanced",
    "VK_GOOGLE_display_timing",
};

#define DEVICE_EXTENSION_COUNT (sizeof(g_deviceExtensions) / sizeof(g_deviceExtensions[0]))

/* ===================================================================
 * Device Limits (key values from binary analysis)
 * =================================================================== */
static const VkPhysicalDeviceLimits g_xclipseLimits = {
    .maxImageDimension1D           = 16384,
    .maxImageDimension2D           = 16384,
    .maxImageDimension3D           = 2048,
    .maxImageDimensionCube         = 16384,
    .maxImageArrayLayers           = 2048,
    .maxTexelBufferElements        = 268435456,
    .maxUniformBufferRange         = 65536,
    .maxStorageBufferRange         = 0xFFFFFFFF,
    .maxPushConstantsSize          = 256,
    .maxMemoryAllocationCount      = 4096,
    .maxSamplerAllocationCount     = 4000,
    .maxBoundDescriptorSets        = 32,
    .maxPerStageDescriptorSamplers         = 1048576,
    .maxPerStageDescriptorUniformBuffers   = 1048576,
    .maxPerStageDescriptorStorageBuffers   = 1048576,
    .maxPerStageDescriptorSampledImages    = 1048576,
    .maxPerStageDescriptorStorageImages    = 1048576,
    .maxPerStageDescriptorInputAttachments = 1048576,
    .maxPerStageResources                  = 1048576,
    .maxComputeWorkGroupCount      = { 65535, 65535, 65535 },
    .maxComputeWorkGroupInvocations = 1024,
    .maxComputeWorkGroupSize       = { 1024, 1024, 1024 },
    .subPixelPrecisionBits         = 8,
    .maxDrawIndexedIndexValue      = 0xFFFFFFFF,
    .maxDrawIndirectCount          = 0xFFFFFFFF,
    .maxSamplerAnisotropy          = 16.0f,
    .maxViewports                  = 16,
    .maxViewportDimensions         = { 16384, 16384 },
    .maxFramebufferWidth           = 16384,
    .maxFramebufferHeight          = 16384,
    .maxFramebufferLayers          = 2048,
    .framebufferColorSampleCounts  = 0x0F,  /* 1, 2, 4, 8 */
    .framebufferDepthSampleCounts  = 0x0F,
    .maxColorAttachments           = 8,
    .maxClipDistances              = 8,
    .maxCullDistances              = 8,
    .maxCombinedClipAndCullDistances = 8,
};

#endif /* VK_DEVICE_C */
