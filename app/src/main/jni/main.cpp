#include <list>
#include <vector>
#include <string.h>
#include <pthread.h>
#include <thread>
#include <cstring>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <iostream>
#include <dlfcn.h>
#include "Includes/Logger.h"
#include "Includes/obfuscate.h"
#include "Includes/Utils.h"
#include "KittyMemory/MemoryPatch.h"
//SandHook - Modern ARM64 hooking
#include "SandHook/SandHook.h"
#define targetLibName OBFUSCATE("libanort.so")
#include "Includes/Macros.h"
#define LibUE4 OBFUSCATE("libUE4.so")
#define Libanogs OBFUSCATE("libanogs.so")
#define Libanort OBFUSCATE("libanort.so")
#define targetLibName OBFUSCATE("libUE4.so")
#define targetLibName OBFUSCATE("libanogs.so")
#define targetLibName OBFUSCATE("libanort.so")


int Return_0()
{
    return 0;
}

//================ SANDHOOK TEST SETUP ================
__int64_t __fastcall (*osub_1E3004)(__int64_t a1, char* a2, char a3);
__int64_t __fastcall sub_1E3004(__int64_t a1, char* a2, char a3)
{
    LOGI(OBFUSCATE("HOOK TRIGGERED: sub_1E3004 called with param2=%s"), a2 ? (char*)a2 : OBFUSCATE("NULL"));
    
    if(strstr(a2, OBFUSCATE("opcode_crash"))||
       strstr(a2, OBFUSCATE("opcode_scan"))||
       strstr(a2, OBFUSCATE("various_opcode")))
    {
        LOGI(OBFUSCATE("✓ BLOCKED OPCODE: %s"), a2);
        return 0LL;
    }
    
    LOGI(OBFUSCATE("✓ ALLOWED - Calling original function"));
    return osub_1E3004(a1, a2, a3);
}

// Test hook function
int test_hook_zero() {
    LOGI(OBFUSCATE("✓ TEST HOOK TRIGGERED - returning 0"));
    return 0;
}

// Setup SandHook test
void setup_sandhook_test() {
    LOGI(OBFUSCATE("========== SandHook TEST START =========="));
    
    // Test 1: Hook with original preservation
    LOGI(OBFUSCATE("Test 1: Installing hook at 0x1E3004 in libanogs.so..."));
    void *target1 = (void *)getAbsoluteAddress(OBFUSCATE("libanogs.so"), 0x1E3004);
    if (target1) {
        int ret = SandHook_HookFunction(target1, (void *)sub_1E3004, (void **)&osub_1E3004);
        if (ret == SANDHOOK_SUCCESS) {
            LOGI(OBFUSCATE("✓ Hook 1 SUCCESS at %p"), target1);
        } else {
            LOGE(OBFUSCATE("✗ Hook 1 FAILED with code: %d"), ret);
        }
    } else {
        LOGE(OBFUSCATE("✗ Could not resolve target address for Hook 1"));
    }
    
    // Test 2: Simple return-zero hook
    LOGI(OBFUSCATE("Test 2: Installing return-zero hook at 0xDF040..."));
    void *target2 = (void *)getAbsoluteAddress(OBFUSCATE("libanogs.so"), 0xDF040);
    if (target2) {
        int ret = SandHook_HookFunction(target2, (void *)test_hook_zero, NULL);
        if (ret == SANDHOOK_SUCCESS) {
            LOGI(OBFUSCATE("✓ Hook 2 SUCCESS at %p"), target2);
        } else {
            LOGE(OBFUSCATE("✗ Hook 2 FAILED with code: %d"), ret);
        }
    } else {
        LOGE(OBFUSCATE("✗ Could not resolve target address for Hook 2"));
    }
    
    LOGI(OBFUSCATE("========== SandHook TEST COMPLETE =========="));
}

void * hack_thread(void *) {
    LOGI(OBFUSCATE("Loading....")); 
    do {
        sleep(1);
    } while (!isLibraryLoaded(targetLibName));
    
    LOGI(OBFUSCATE("✓ Target library loaded! Setting up hooks..."));
    
    // Activate SandHook tests
    setup_sandhook_test();
    
    LOGI(OBFUSCATE("✓ Hook setup complete. Ready for testing!"));
    return NULL;
}

__attribute__((constructor))
void lib_main() {
pthread_t ptid;
pthread_create(&ptid, NULL, hack_thread, NULL);
}


