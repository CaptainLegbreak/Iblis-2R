#include "D2R/Allocator.h"
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

extern const char g_0000000141756BF0[];   // 0x0000000141756BF0
extern const char g_0000000141756C08[];   // 0x0000000141756C08

struct Object_140803DD0
{
    const void* pVtbl;          // 0x00
    char pad08[0x10 - 0x08];
    const void* pVtbl2;         // 0x10
    char pad18[0x38 - 0x18];
    void* hHandle;              // 0x38
};

struct Object_140801DB0;
void sub_0000000140801DB0(Object_140801DB0* pThis);   // 0x0000000140801DB0

// Scalar deleting destructor.
// 0x0000000140803DD0
Object_140803DD0* sub_0000000140803DD0(Object_140803DD0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141756BF0;
    pThis->pVtbl2 = g_0000000141756C08;
    if (pThis->hHandle != (void*)-1)
    {
        CloseHandle(pThis->hHandle);
        pThis->hHandle = (void*)-1;
    }
    sub_0000000140801DB0((Object_140801DB0*)pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
