#include "D2R/Allocator.h"
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

extern const char g_0000000141669AC0[];   // 0x0000000141669AC0
extern const char g_0000000141669AE0[];   // 0x0000000141669AE0

struct Object_140792CB0
{
    const void* pVtbl;          // 0x00
    char pad08[0x10 - 0x08];
    const void* pVtbl2;         // 0x10
    char pad18[0x38 - 0x18];
    void* hHandle;              // 0x38
};

struct Object_140790C90;
void sub_0000000140790C90(Object_140790C90* pThis);   // 0x0000000140790C90

// Scalar deleting destructor.
// 0x0000000140792CB0
Object_140792CB0* sub_0000000140792CB0(Object_140792CB0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141669AC0;
    pThis->pVtbl2 = g_0000000141669AE0;
    if (pThis->hHandle != (void*)-1)
    {
        CloseHandle(pThis->hHandle);
        pThis->hHandle = (void*)-1;
    }
    sub_0000000140790C90((Object_140790C90*)pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
