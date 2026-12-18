// bc recursive_mutex destructor (win32): asserts it is not held (+0x10) and deletes the critical section.
#include "D2Assert.h"

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* pCriticalSection);

struct sub_000000014122C5A0_Mutex
{
    unsigned char aSection[0x10];                    // +0x00
    void* pOwner;                                    // +0x10
};

// 0x000000014122C5A0
void sub_000000014122C5A0(sub_000000014122C5A0_Mutex* pMutex)
{
#line 24 "package_cache\\bc\\0.13.9\\src\\recursive_mutex.win32.cpp"
    D2_ASSERT(pMutex->pOwner == nullptr);
    DeleteCriticalSection(pMutex);
}
