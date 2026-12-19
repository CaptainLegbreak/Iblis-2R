#include "D2R/Allocator.h"
// Marks the child field present and creates it on first use (an empty 0x20-byte message from the default allocator).

extern const char g_000000014174BD68[];   // 0x000000014174BD68

struct Child_1407293E0
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

inline Child_1407293E0* Construct(void* pMemory)
{
    Child_1407293E0* pChild = static_cast<Child_1407293E0*>(pMemory);
    pChild->pVtbl = (void**)g_000000014174BD68;
    pChild->p08 = nullptr;
    pChild->p10 = nullptr;
    pChild->p18 = nullptr;
    return pChild;
}

struct Message_1407293E0
{
    char pad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char pad14[0x18 - 0x14];
    Child_1407293E0* pChild;                // 0x18
};

// 0x00000001407293E0
Child_1407293E0* sub_00000001407293E0(Message_1407293E0* pThis)
{
    pThis->nHasBits |= 1;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Allocate(0x20, 0x10);
        pThis->pChild = pMemory ? Construct(pMemory) : nullptr;
    }
    return pThis->pChild;
}
