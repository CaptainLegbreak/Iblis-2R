#include "D2R/Allocator.h"
// Sets flag 0x8000 and returns the lazily made helper object, creating it (0x28 bytes, 16-aligned, from the default
// allocator) on first use; a failed allocation leaves the pointer null.
#include <new>

extern const char g_0000000141750D68[];   // 0x0000000141750D68

struct Helper_0000000140C82CE0
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    short n1C;                              // 0x1C
    int n20;                                // 0x20

    Helper_0000000140C82CE0()
    {
        pVtbl = g_0000000141750D68;
        p08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n10 = 0;
    }
};

typedef unsigned long long size_t;

struct Owner_0000000140C82CE0
{
    char a00[0x10];
    unsigned int nFlags;                    // 0x10
    char a14[0xA0 - 0x14];
    Helper_0000000140C82CE0* pHelper;       // 0xA0
};

// 0x0000000140C82CE0
Helper_0000000140C82CE0* sub_0000000140C82CE0(Owner_0000000140C82CE0* pThis)
{
    pThis->nFlags |= 0x8000;
    if (!pThis->pHelper)
    {
        void* pMemory = GetAllocator()->Allocate(0x28, 0x10);
        Helper_0000000140C82CE0* p = pMemory ? new (pMemory) Helper_0000000140C82CE0() : 0;
        pThis->pHelper = p;
    }
    return pThis->pHelper;
}
