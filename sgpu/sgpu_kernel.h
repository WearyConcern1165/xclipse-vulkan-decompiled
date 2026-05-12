/*
 * sgpu_kernel.h - SGPU Kernel Interface (reconstructed)
 * Reverse-engineered from vulkan.samsung.so
 *
 * Samsung's SGPU kernel driver is a fork of AMD's amdgpu kernel driver.
 * These functions are called via ioctl() to communicate with the GPU hardware.
 * Sysfs path: /sys/devices/platform/%s/sgpu_devfreq/
 */

#ifndef SGPU_KERNEL_H
#define SGPU_KERNEL_H

#include <stdint.h>

/* ===================================================================
 * Device Management
 * =================================================================== */
int amdgpu_device_initialize(int fd, uint32_t* major_version,
                              uint32_t* minor_version, void** device_handle);
int amdgpu_device_deinitialize(void* device_handle);
int amdgpu_query_gpu_info(void* device_handle, void* info);
int amdgpu_query_heap_info(void* device_handle, uint32_t heap,
                            uint32_t flags, void* info);
int amdgpu_query_hw_ip_info(void* device_handle, unsigned type,
                             unsigned ip_instance, void* info);
int amdgpu_query_hw_ip_count(void* device_handle, unsigned type,
                              uint32_t* count);
int amdgpu_query_sensor_info(void* device_handle, unsigned sensor_type,
                              unsigned size, void* value);
int amdgpu_get_marketing_name(void* device_handle);

/* Samsung-specific extensions */
int sgpu_query_soc_info(void* device_handle, void* soc_info);
int sgpu_instance_data_destroy(void* instance_data);

/* ===================================================================
 * Buffer Object Management
 * =================================================================== */
int amdgpu_bo_alloc(void* device_handle, void* alloc_buffer, void** buf_handle);
int amdgpu_bo_import(void* device_handle, unsigned type,
                      void* import_data, void** buf_handle);
int amdgpu_bo_export(void* buf_handle, unsigned type, uint32_t* shared_handle);
int amdgpu_bo_cpu_map(void* buf_handle, void** cpu);
int amdgpu_bo_query_info(void* buf_handle, void* info);
int amdgpu_bo_set_metadata(void* buf_handle, void* metadata);
int amdgpu_bo_get_phys_address(void* buf_handle, uint64_t* phys);
int amdgpu_bo_va_op(void* buf_handle, uint64_t offset, uint64_t size,
                     uint64_t addr, uint64_t flags, uint32_t ops);
int amdgpu_bo_va_op_raw(void* device_handle, void* buf_handle,
                          uint64_t offset, uint64_t size, uint64_t addr,
                          uint64_t flags, uint32_t ops);
int amdgpu_bo_list_create(void* device_handle, uint32_t number_of_buffers,
                           void** buffers, uint8_t* priorities, void** result);
int amdgpu_bo_list_create_raw(void* device_handle, uint32_t number_of_buffers,
                                void* list_raw, void** result);
int amdgpu_bo_list_destroy(void* handle);
int amdgpu_bo_list_destroy_raw(void* device_handle, uint32_t handle);
int amdgpu_create_bo_from_user_mem(void* device_handle, void* cpu,
                                     uint64_t size, void** buf_handle);
int amdgpu_find_bo_by_cpu_mapping(void* device_handle, void* cpu,
                                    uint64_t size, void** buf_handle,
                                    uint64_t* offset_in_bo);

/* ===================================================================
 * Virtual Address Management
 * =================================================================== */
int amdgpu_va_range_alloc(void* device_handle, unsigned va_range_type,
                           uint64_t size, uint64_t va_base_alignment,
                           uint64_t va_base_required, uint64_t* va_base_allocated,
                           void** va_range_handle, uint64_t flags);
int amdgpu_va_range_free(void* va_range_handle);
int amdgpu_va_range_query(void* device_handle, unsigned type,
                           uint64_t* start, uint64_t* end);

/* ===================================================================
 * Command Submission
 * =================================================================== */
int amdgpu_cs_submit(void* context, uint64_t flags, void* ibs_request,
                      uint32_t number_of_requests);
int amdgpu_cs_query_fence_status(void* fence, uint64_t timeout_ns,
                                   uint64_t flags, uint32_t* expired);
int amdgpu_cs_wait_fences(void* fences, uint32_t fence_count,
                           int wait_all, uint64_t timeout_ns,
                           uint32_t* status, uint32_t* first);
int amdgpu_cs_ctx_create2(void* device_handle, uint32_t priority,
                            void** context);
int amdgpu_cs_ctx_create3(void* device_handle, uint32_t priority,
                            uint32_t flags, void** context);
int amdgpu_cs_ctx_free(void* context);
int amdgpu_cs_chunk_fence_to_dep(void* fence, void* dep);
int amdgpu_cs_chunk_fence_info_to_data(void* fence_info, void* data);

/* ===================================================================
 * Sync Objects
 * =================================================================== */
int amdgpu_cs_create_syncobj(void* device_handle, uint32_t* handle);
int amdgpu_cs_destroy_syncobj(void* device_handle, uint32_t handle);
int amdgpu_cs_export_syncobj(void* device_handle, uint32_t handle, int* fd);
int amdgpu_cs_import_syncobj(void* device_handle, int fd, uint32_t* handle);
int amdgpu_cs_syncobj_wait(void* device_handle, uint32_t* handles,
                             unsigned num_handles, int64_t timeout_nsec,
                             unsigned flags, uint32_t* first_signaled);
int amdgpu_cs_syncobj_signal(void* device_handle, uint32_t* handles,
                               uint32_t num_handles);
int amdgpu_cs_syncobj_reset(void* device_handle, uint32_t* handles,
                              uint32_t num_handles);
int amdgpu_cs_syncobj_query(void* device_handle, uint32_t* handles,
                              uint64_t* points, uint32_t num_handles);
int amdgpu_cs_syncobj_query2(void* device_handle, uint32_t* handles,
                               uint64_t* points, uint32_t num_handles,
                               uint32_t flags);
int amdgpu_cs_syncobj_transfer(void* device_handle, uint32_t dst_handle,
                                 uint64_t dst_point, uint32_t src_handle,
                                 uint64_t src_point, uint32_t flags);
int amdgpu_cs_syncobj_timeline_wait(void* device_handle, uint32_t* handles,
                                      uint64_t* points, unsigned num_handles,
                                      int64_t timeout_nsec, unsigned flags,
                                      uint32_t* first_signaled);
int amdgpu_cs_syncobj_export_sync_file2(void* device_handle, uint32_t handle,
                                          uint64_t point, uint32_t flags, int* fd);
int amdgpu_cs_syncobj_import_sync_file(void* device_handle, uint32_t handle,
                                         int fd);
int amdgpu_cs_syncobj_import_sync_file2(void* device_handle, uint32_t handle,
                                          uint64_t point, int fd);

/* ===================================================================
 * Semaphores
 * =================================================================== */
int amdgpu_cs_create_semaphore(void** sem);
int amdgpu_cs_signal_semaphore(void* context, void* sem);
int amdgpu_cs_destroy_semaphore(void* sem);

#endif /* SGPU_KERNEL_H */
