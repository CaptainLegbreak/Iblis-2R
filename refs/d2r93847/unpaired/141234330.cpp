// bc sync_event wait: waits for the handle without a timeout and asserts it was signalled.
#include "D2Assert.h"

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);

struct sub_0000000141234330_Object
{
    void* hHandle;                                   // +0x00
};

// 0x0000000141234330
void sub_0000000141234330(sub_0000000141234330_Object* pObject)
{
    const unsigned long nResult = WaitForSingleObject(pObject->hHandle, 0xFFFFFFFF);
#line 44 "package_cache\\bc\\0.13.9\\src\\sync_event.win32.cpp"
    D2_ASSERT(nResult == 0);
}
