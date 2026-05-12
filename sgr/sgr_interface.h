/*
 * sgr_interface.h - Samsung Graphics Resource (Gralloc) Interface
 * Reverse-engineered from vulkan.samsung.so
 *
 * These functions are imported from:
 *   android.hardware.graphics.mapper@4.0-impl-sgr.so
 *
 * SGR is Samsung's proprietary gralloc implementation that manages
 * hardware buffer metadata including DCC (Delta Color Compression)
 * settings specific to AMD RDNA GPUs.
 */

#ifndef SGR_INTERFACE_H
#define SGR_INTERFACE_H

#include <stdint.h>
#include <stddef.h>
#include <cutils/native_handle.h>

/* ===================================================================
 * Basic Metadata Queries
 * =================================================================== */
size_t sgr_intf_get_sgr_metadata_allocation_size(const native_handle_t* handle);
int    sgr_intf_get_sgr_metadata_alloc_format(const native_handle_t* handle);
int    sgr_intf_get_sgr_metadata_dataspace(const native_handle_t* handle);
int    sgr_intf_get_sgr_metadata_alloc_layout(const native_handle_t* handle);
int    sgr_intf_get_sgr_metadata_usage(const native_handle_t* handle);
int    sgr_intf_get_sgr_metadata_num_allocs(const native_handle_t* handle);
int    sgr_intf_get_sgr_metadata_num_plane_layouts(const native_handle_t* handle);

/* ===================================================================
 * DCC (Delta Color Compression) Metadata - AMD RDNA specific
 * These control GPU-specific compression for render targets.
 * =================================================================== */

/* Swizzle mode for DCC */
int  sgr_intf_get_sgr_metadata_gpu_dcc_sw_mode(const native_handle_t* handle);
void sgr_intf_set_sgr_metadata_gpu_dcc_sw_mode(native_handle_t* handle, uint32_t value);

/* Pipe alignment for DCC */
int  sgr_intf_get_sgr_metadata_gpu_dcc_is_pipe_aligned(const native_handle_t* handle);
void sgr_intf_set_sgr_metadata_gpu_dcc_is_pipe_aligned(native_handle_t* handle, uint32_t value);

/* Maximum compressed block size */
int  sgr_intf_get_sgr_metadata_gpu_dcc_max_compressed_block_size(const native_handle_t* handle);
void sgr_intf_set_sgr_metadata_gpu_dcc_max_compressed_block_size(native_handle_t* handle, uint32_t value);

/* Maximum uncompressed block size */
int  sgr_intf_get_sgr_metadata_gpu_dcc_max_uncompressed_block_size(const native_handle_t* handle);
void sgr_intf_set_sgr_metadata_gpu_dcc_max_uncompressed_block_size(native_handle_t* handle, uint32_t value);

/* Independent 64-byte block size */
int  sgr_intf_get_sgr_metadata_gpu_dcc_independent_block_size_64(const native_handle_t* handle);
void sgr_intf_set_sgr_metadata_gpu_dcc_independent_block_size_64(native_handle_t* handle, uint32_t value);

/* Independent 128-byte block size */
int  sgr_intf_get_sgr_metadata_gpu_dcc_independent_block_size_128(const native_handle_t* handle);
void sgr_intf_set_sgr_metadata_gpu_dcc_independent_block_size_128(native_handle_t* handle, uint32_t value);

/* GPU metadata initialization flag */
int  sgr_intf_get_sgr_metadata_gpu_is_metadata_initialized(const native_handle_t* handle);
void sgr_intf_set_sgr_metadata_gpu_is_metadata_initialized(native_handle_t* handle, uint32_t value);

/* ===================================================================
 * Plane Layout Queries
 * =================================================================== */
size_t sgr_intf_get_sgr_metadata_plane_layouts_stride_in_bytes(const native_handle_t* handle, int plane);
size_t sgr_intf_get_sgr_metadata_plane_layouts_height_in_samples(const native_handle_t* handle, int plane);
size_t sgr_intf_get_sgr_metadata_plane_layouts_total_size_in_bytes(const native_handle_t* handle, int plane);
size_t sgr_intf_get_sgr_metadata_plane_layouts_offset_in_bytes(const native_handle_t* handle, int plane);

/* ===================================================================
 * Allocation Info Queries
 * =================================================================== */
size_t sgr_intf_get_sgr_metadata_allocs_header_offset(const native_handle_t* handle, int alloc, int plane);
size_t sgr_intf_get_sgr_metadata_allocs_payload_offset(const native_handle_t* handle, int alloc, int plane);
size_t sgr_intf_get_sgr_metadata_allocs_alignment(const native_handle_t* handle, int alloc);

/* ===================================================================
 * Private Handle Access
 * =================================================================== */
int    sgr_intf_get_private_handle_t_fds(const native_handle_t* handle, int index);
size_t sgr_intf_get_private_handle_t_alloc_infos_size(const native_handle_t* handle, int index);

#endif /* SGR_INTERFACE_H */
