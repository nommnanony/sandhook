// SandHook Usage Examples
// Save as reference or uncomment in main.cpp to use

#include "SandHook/SandHook.h"
#include "Includes/Utils.h"
#include "Includes/Logger.h"
#include "Includes/obfuscate.h"

//=============================================================================
// EXAMPLE 1: Function Hook with Original Preservation
//=============================================================================

// Define original function pointer
typedef __int64_t __fastcall (*original_sub_1E3004_t)(__int64_t a1, char* a2, char a3);
original_sub_1E3004_t original_sub_1E3004 = NULL;

// Replacement function
__int64_t __fastcall hooked_sub_1E3004(__int64_t a1, char* a2, char a3) {
    // Block specific operations
    if (strstr(a2, OBFUSCATE("opcode_crash")) ||    
        strstr(a2, OBFUSCATE("opcode_scan")) ||
        strstr(a2, OBFUSCATE("various_opcode"))) {
        LOGI(OBFUSCATE("Blocked opcode: %s"), a2);
        return 0LL;
    }
    
    // Call original function for allowed operations
    return original_sub_1E3004(a1, a2, a3);
}

void setup_hook_example1() {
    void *target = (void *)getAbsoluteAddress(OBFUSCATE("libanogs.so"), 0x1E3004);
    if (target) {
        int ret = SandHook_HookFunction(target, (void *)hooked_sub_1E3004, (void **)&original_sub_1E3004);
        if (ret == SANDHOOK_SUCCESS) {
            LOGI(OBFUSCATE("Hook installed successfully at 0x1E3004"));
        } else {
            LOGE(OBFUSCATE("Hook failed with code: %d"), ret);
        }
    }
}

//=============================================================================
// EXAMPLE 2: Simple Return-Zero Hook (No Original)
//=============================================================================

int hook_return_zero() {
    return 0;
}

void setup_hook_example2() {
    void *target = (void *)getAbsoluteAddress(OBFUSCATE("libanogs.so"), 0xDF040);
    if (target) {
        // No need to store original if we're just returning 0
        SandHook_HookFunction(target, (void *)hook_return_zero, NULL);
        LOGI(OBFUSCATE("Kill hook installed"));
    }
}

//=============================================================================
// EXAMPLE 3: Memory Patching
//=============================================================================

void setup_patch_example() {
    // Patch libUE4.so at offset 0x0 with bytes 01 01 00 00
    void *target = (void *)getAbsoluteAddress(OBFUSCATE("libUE4.so"), 0x0);
    if (target) {
        uint8_t patch_data[] = {0x01, 0x01, 0x00, 0x00};
        int ret = SandHook_PatchMemory(target, patch_data, sizeof(patch_data));
        if (ret == SANDHOOK_SUCCESS) {
            LOGI(OBFUSCATE("Memory patch applied successfully"));
        } else {
            LOGE(OBFUSCATE("Memory patch failed with code: %d"), ret);
        }
    }
}

//=============================================================================
// EXAMPLE 4: Multi-Hook Setup
//=============================================================================

void setup_all_hooks() {
    LOGI(OBFUSCATE("Setting up SandHook hooks..."));
    
    setup_hook_example1();  // Function hook with filtering
    setup_hook_example2();  // Simple return-zero hook
    setup_patch_example();  // Memory patch
    
    LOGI(OBFUSCATE("All hooks configured"));
}

//=============================================================================
// HOW TO USE IN hack_thread:
//
// void * hack_thread(void *) {
//     LOGI(OBFUSCATE("Loading...."));
//     do {
//         sleep(1);
//     } while (!isLibraryLoaded(targetLibName));
//     
//     // Install hooks
//     setup_all_hooks();
//     
//     return NULL;
// }
//=============================================================================
