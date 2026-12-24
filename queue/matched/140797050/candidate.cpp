#include "D2R/Allocator.h"
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

extern const char g_0000000141669E10[];   // 0x0000000141669E10
extern const char g_0000000141669648[];   // 0x0000000141669648

struct Base_14078ED00
{
    const void* pVtbl;   // 0x00
};

struct Buffers_14078ED00 : Base_14078ED00
{
    void* pFirst;    // 0x08
    void* p10;       // 0x10
    void* pSecond;   // 0x18
    // 0x000000014078ED00
    ~Buffers_14078ED00();
};

struct Object_140797050
{
    const void* pVtbl;          // 0x00
    char pad08[0x20 - 0x08];
    char tMember20[0x20];       // 0x20
    void* hHandle;              // 0x40
    char pad48[0x60 - 0x48];
    Buffers_14078ED00 tBuffers;  // 0x60
};

struct SmallArray_000000014077F7A0;
void sub_000000014077F7A0(SmallArray_000000014077F7A0* pArray);   // 0x000000014077F7A0

// Scalar deleting destructor.
// 0x0000000140797050
Object_140797050* sub_0000000140797050(Object_140797050* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141669E10;
    pThis->tBuffers.~Buffers_14078ED00();
    pThis->pVtbl = g_0000000141669648;
    if (pThis->hHandle)
        CloseHandle(pThis->hHandle);
    sub_000000014077F7A0(reinterpret_cast<SmallArray_000000014077F7A0*>(pThis->tMember20));
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
