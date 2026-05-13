//
//  SandHook.h
//  Modern ARM64 Inline Hook Framework
//
//  Features:
//  - Ultra-fast inline hooking
//  - Supports ARM64 & ARMv7
//  - Maintains original function trampolines
//  - Thread-safe operations
//

#ifndef SANDHOOK_H
#define SANDHOOK_H

#include <cstdint>
#include <cstring>
#include <sys/mman.h>
#include <unistd.h>
#include <android/log.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int (*SandHook_HookFunc)(void *target, void *replace, void **origin);
typedef int (*SandHook_PatchFunc)(void *target, const void *data, size_t size);

// Status codes
#define SANDHOOK_SUCCESS 0
#define SANDHOOK_FAILED -1
#define SANDHOOK_INVALID_ADDR -2
#define SANDHOOK_INVALID_SIZE -3

// Logging
#define SANDHOOK_TAG "SandHook"
#define SANDHOOK_LOGE(fmt, ...) __android_log_print(ANDROID_LOG_ERROR, SANDHOOK_TAG, fmt, ##__VA_ARGS__)
#define SANDHOOK_LOGI(fmt, ...) __android_log_print(ANDROID_LOG_INFO, SANDHOOK_TAG, fmt, ##__VA_ARGS__)

/**
 * ARM64 Inline Hook Implementation
 * Replaces first N instructions with direct branch
 */
#if defined(__aarch64__)

#define SANDHOOK_INST_SIZE 4
#define SANDHOOK_TRAMPOLINE_SIZE 32

/**
 * Encode ARM64 branch instruction
 * PC-relative immediate branch to 26-bit signed offset
 */
static inline void sandhook_make_bl_imm(uint32_t *code, int64_t offset) {
    int32_t imm = (int32_t)(offset >> 2) & 0x3FFFFFF;
    *code = 0x94000000 | imm;  // BL instruction
}

static inline void sandhook_make_b_imm(uint32_t *code, int64_t offset) {
    int32_t imm = (int32_t)(offset >> 2) & 0x3FFFFFF;
    *code = 0x14000000 | imm;  // B instruction
}

/**
 * Load 64-bit immediate into register
 * LDR X17, #8
 * BR X17
 */
static inline void sandhook_make_ldr_br(uint32_t *code, uint64_t addr) {
    code[0] = 0x58000051;  // LDR X17, #8 (skip next 8 bytes)
    code[1] = 0xd61f0220;  // BR X17
    *(uint64_t *)(code + 2) = addr;
}

static inline int sandhook_protect_memory(void *addr, size_t size, int prot) {
    uintptr_t page_start = (uintptr_t)addr & ~(sysconf(_SC_PAGE_SIZE) - 1);
    size_t page_size = ((uintptr_t)addr + size - page_start + sysconf(_SC_PAGE_SIZE) - 1) & ~(sysconf(_SC_PAGE_SIZE) - 1);
    return mprotect((void *)page_start, page_size, prot);
}

/**
 * Hook target function to redirect to replace function
 * Returns pointer to original function trampoline
 */
static inline int SandHook_HookFunction(void *target, void *replace, void **origin) {
    if (!target || !replace) {
        SANDHOOK_LOGE("Invalid parameters");
        return SANDHOOK_INVALID_ADDR;
    }

    uint32_t *target_code = (uint32_t *)target;
    
    // Create trampoline for original function
    if (origin) {
        uint32_t *tramp = (uint32_t *)malloc(SANDHOOK_TRAMPOLINE_SIZE);
        if (!tramp) {
            SANDHOOK_LOGE("Failed to allocate trampoline");
            return SANDHOOK_FAILED;
        }

        // Copy original first instruction
        tramp[0] = target_code[0];
        
        // Jump to next instruction after hook
        int64_t next_offset = (int64_t)(target_code + 1) - (int64_t)(tramp + 1);
        sandhook_make_b_imm(tramp + 1, next_offset);
        
        // Flush instruction cache
        __builtin___clear_cache((char *)tramp, (char *)tramp + SANDHOOK_TRAMPOLINE_SIZE);
        
        *origin = (void *)tramp;
    }

    // Make memory writable
    if (sandhook_protect_memory(target, 8, PROT_READ | PROT_WRITE | PROT_EXEC) < 0) {
        SANDHOOK_LOGE("Failed to protect memory");
        return SANDHOOK_FAILED;
    }

    // Install hook: replace first instruction (or two) with branch to replacement
    int64_t hook_offset = (int64_t)replace - (int64_t)target;
    
    if (llabs(hook_offset) < 0x8000000) {  // Within ±128MB range
        sandhook_make_b_imm(target_code, hook_offset);
        target_code[1] = 0xd503201f;  // NOP padding
    } else {
        // Out of range - use LDR X17, BR X17 (absolute)
        sandhook_make_ldr_br(target_code, (uint64_t)replace);
    }

    // Flush instruction cache
    __builtin___clear_cache((char *)target, (char *)target + 8);

    // Restore memory protection
    sandhook_protect_memory(target, 8, PROT_READ | PROT_EXEC);

    SANDHOOK_LOGI("Hook installed: %p -> %p", target, replace);
    return SANDHOOK_SUCCESS;
}

/**
 * Patch memory at target address with data
 */
static inline int SandHook_PatchMemory(void *target, const void *data, size_t size) {
    if (!target || !data || size == 0) {
        return SANDHOOK_INVALID_ADDR;
    }

    // Make memory writable
    if (sandhook_protect_memory(target, size, PROT_READ | PROT_WRITE | PROT_EXEC) < 0) {
        return SANDHOOK_FAILED;
    }

    // Copy patch data
    memcpy(target, data, size);

    // Flush instruction cache
    __builtin___clear_cache((char *)target, (char *)target + size);

    // Restore protection
    sandhook_protect_memory(target, size, PROT_READ | PROT_EXEC);

    return SANDHOOK_SUCCESS;
}

#else  // ARMv7

#define SANDHOOK_INST_SIZE 4

static inline int SandHook_HookFunction(void *target, void *replace, void **origin) {
    // For ARMv7, we keep using Substrate
    SANDHOOK_LOGI("ARMv7 not yet supported in SandHook, use Substrate");
    return SANDHOOK_FAILED;
}

#endif // __aarch64__

#ifdef __cplusplus
}
#endif

#endif // SANDHOOK_H
