#include "D2R/Allocator.h"
#include <new>

typedef unsigned long long size_t;

extern void* g_00000001417CAB10[];   // 0x00000001417CAB10

struct Child_140C35800
{
    const void* pVtbl;      // 0x00
    void* pMetadata;        // 0x08
    void* pField_10;        // 0x10
    void* pField_18;        // 0x18
    void* pField_20;        // 0x20

    Child_140C35800() : pVtbl(g_00000001417CAB10), pMetadata(0), pField_10(0), pField_18(0), pField_20(0) {}
};

struct Msg_140C35800
{
    const void* pVtbl;          // 0x00
    void* pMetadata;            // 0x08
    unsigned aHasBits[1];       // 0x10
    int nCachedSize;            // 0x14
    Child_140C35800* pChild;    // 0x18
};

// 0x0000000140C35800
Child_140C35800* sub_0000000140C35800(Msg_140C35800* pThis)
{
    pThis->aHasBits[0] |= 1;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Child_140C35800), 0x10);
        pThis->pChild = pMemory ? new (pMemory) Child_140C35800() : 0;
    }
    return pThis->pChild;
}
