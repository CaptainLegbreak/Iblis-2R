#include "D2R/Allocator.h"
struct HINSTANCE__;
extern "C" __declspec(dllimport) int FreeLibrary(HINSTANCE__* hLibModule);

extern const char g_000000014167C708[];   // 0x000000014167C708
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Library_1409C8620
{
    const void* pVtbl;                      // 0x00
    unsigned char pad08[0x70 - 0x08];
    HINSTANCE__* hModule;                   // 0x70
};

// Scalar deleting destructor: unloads the module, resets to the base vtable, then frees through the default allocator when bit 0 is set.
// 0x00000001409C8620
Library_1409C8620* sub_00000001409C8620(Library_1409C8620* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014167C708;
    if (pThis->hModule)
        FreeLibrary(pThis->hModule);
    pThis->pVtbl = g_0000000141645A60;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
