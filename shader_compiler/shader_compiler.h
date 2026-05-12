/*
 * shader_compiler.h - Shader Compiler Interface (reconstructed)
 * Reverse-engineered from vulkan.samsung.so
 *
 * Source paths (from binary):
 *   ../../../drivers/xgl/icd/api/compiler_solution_scpc.cpp
 *   scpcStreamout.cpp
 * 
 * Samsung's driver uses AMD's SC (Shader Compiler) for compiling
 * SPIR-V to GFX40x ISA. The SC is a closed-source component.
 *
 * LLPC (open-source alternative) can be used as a replacement.
 */

#ifndef SHADER_COMPILER_H
#define SHADER_COMPILER_H

#include <stdint.h>

/* GFX ASIC targets (from SC debug strings) */
typedef enum GfxAsicTarget {
    GFX_ASIC_GFX1010 = 0,   /* Navi10 (RDNA1) */
    GFX_ASIC_GFX1030 = 1,   /* Navi21 (RDNA2) */
    GFX_ASIC_GFX1100 = 2,   /* Navi31 (RDNA3) */
    /* Samsung-specific */
    GFX_ASIC_GFX401  = 10,  /* Xclipse 920 (Exynos 2200) */
    GFX_ASIC_GFX402  = 11,  /* Xclipse 930 */
    GFX_ASIC_GFX403  = 12,  /* Xclipse 940 (Exynos 2400) */
    GFX_ASIC_GFX404  = 13,  /* Future */
    GFX_ASIC_GFX405  = 14,  /* Future */
} GfxAsicTarget;

/* Shader stage types */
typedef enum ShaderStage {
    SHADER_STAGE_VERTEX     = 0,
    SHADER_STAGE_HULL       = 1,  /* Tessellation Control */
    SHADER_STAGE_DOMAIN     = 2,  /* Tessellation Evaluation */
    SHADER_STAGE_GEOMETRY   = 3,
    SHADER_STAGE_PIXEL      = 4,  /* Fragment */
    SHADER_STAGE_COMPUTE    = 5,
    /* Ray tracing (from binary strings) */
    SHADER_STAGE_RAY_GEN           = 6,
    SHADER_STAGE_ANY_HIT           = 7,
    SHADER_STAGE_CLOSEST_HIT       = 8,
    SHADER_STAGE_MISS              = 9,
    SHADER_STAGE_INTERSECTION      = 10,
    SHADER_STAGE_CALLABLE          = 11,
    SHADER_STAGE_COUNT
} ShaderStage;

/* Wave size (from binary strings) */
typedef enum WaveSize {
    WAVE_SIZE_32 = 32,  /* "Wave32" */
    WAVE_SIZE_64 = 64,  /* "Wave64" */
} WaveSize;

/* ===================================================================
 * SC Compiler Options (from AMD_SC_OPTIONS env var parsing)
 *
 * Debug strings found:
 *   "AMD_SC_OPTIONS"
 *   "AMD_VK_USE_PIPELINE_CACHE"
 *   "AMD_CONFIG_DIR"
 *   "AMD_DEBUG_DIR"
 * =================================================================== */

typedef struct ScCompilerOptions {
    GfxAsicTarget  targetAsic;
    WaveSize       preferredWaveSize;
    int            enableNGG;           /* Next-Gen Geometry */
    int            enableDCC;           /* Delta Color Compression */
    int            enableRayTracing;
    int            usePipelineCache;
    char           configDir[256];
    char           debugDir[256];
} ScCompilerOptions;

/* ===================================================================
 * NGG State (Next-Gen Geometry)
 * String: "nggState.compactMode = "
 * String: "nggState.subgroupSize = "
 * =================================================================== */

typedef struct NggState {
    uint32_t  compactMode;      /* "nggState.compactMode = " */
    uint32_t  subgroupSize;     /* "nggState.subgroupSize = " */
    uint32_t  primsPerSubgroup;
    uint32_t  vertsPerSubgroup;
} NggState;

/* ===================================================================
 * Compiled Shader Info
 * From pipeline dump strings and compiler solution code
 * =================================================================== */

typedef struct CompiledShaderInfo {
    ShaderStage   stage;
    uint32_t      codeSize;       /* ISA binary size */
    const void*   pCode;          /* GFX40x ISA binary */
    uint32_t      numVGPRs;       /* Vector General Purpose Registers */
    uint32_t      numSGPRs;       /* Scalar General Purpose Registers */
    uint32_t      scratchSize;    /* Scratch memory per thread */
    uint32_t      ldsSizePerTg;   /* LDS per thread group (compute) */
    WaveSize      waveSize;       /* Wave32 or Wave64 */
    NggState      nggState;       /* NGG parameters */
} CompiledShaderInfo;

/* ===================================================================
 * Compiler Functions
 * =================================================================== */

/* Initialize the shader compiler for a given ASIC target */
int SC_Initialize(ScCompilerOptions* pOptions);

/* Compile SPIR-V to GFX40x ISA */
int SC_CompileSpirv(
    const uint32_t*       pSpirv,
    size_t                spirvSize,
    ShaderStage           stage,
    const void*           pPipelineState,
    CompiledShaderInfo*   pOutput);

/* Destroy compiled shader resources */
void SC_DestroyShader(CompiledShaderInfo* pShader);

/* Shutdown compiler */
void SC_Shutdown(void);

#endif /* SHADER_COMPILER_H */
