// bc semaphore wait: waits for the handle without a timeout and asserts it was signalled.
#include "D2Assert.h"

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);

struct sub_00000001412347B0_Object
{
    void* hHandle;                                   // +0x00
};

// 0x00000001412347B0
void sub_00000001412347B0(sub_00000001412347B0_Object* pObject)
{
    const unsigned long nResult = WaitForSingleObject(pObject->hHandle, 0xFFFFFFFF);
#line 37 "package_cache\\bc\\0.13.9\\src\\semaphore.win32.cpp"
    D2_ASSERT(nResult == 0);
}
