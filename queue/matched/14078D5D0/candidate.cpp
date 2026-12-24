#include "D2R/Allocator.h"
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct SmallArray_000000014077F7A0
{
    char aData[0x20];
};

struct Worker_14078D5D0
{
    const void* pVtbl;               // 0x00
    char aUnk08[0x18];
    SmallArray_000000014077F7A0 tMember;      // 0x20
    void* hHandle;                   // 0x40
};

extern const char g_0000000141669648[];   // 0x0000000141669648
void sub_000000014077F7A0(SmallArray_000000014077F7A0* pMember);   // 0x000000014077F7A0

// Scalar deleting destructor: resets the vtable, closes the handle if one is open, destroys the member at 0x20,
// then frees the object through the global allocator when bit 0 of the flags is set.
// 0x000000014078D5D0
Worker_14078D5D0* sub_000000014078D5D0(Worker_14078D5D0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141669648;
    if (pThis->hHandle)
        CloseHandle(pThis->hHandle);
    sub_000000014077F7A0(&pThis->tMember);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
