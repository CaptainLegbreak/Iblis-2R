#include "D2R/Allocator.h"
// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
#include <new>

extern const char g_000000014174CBD8[];   // 0x000000014174CBD8

struct SubMessage_14072F080
{
    const void* pVtbl;          // 0x00
    void* pMetadata;            // 0x08
    unsigned int dwHasBits;     // 0x10
    int nCachedSize;            // 0x14
    void* pA;                   // 0x18
    void* pB;                   // 0x20
    bool bC;                    // 0x28

    SubMessage_14072F080()
    {
        pVtbl = g_000000014174CBD8;
        pMetadata = nullptr;
        dwHasBits = 0;
        nCachedSize = 0;
        pA = nullptr;
        pB = nullptr;
        bC = false;
    }
};

struct Message_14072F080
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x20 - 0x14];
    SubMessage_14072F080* pSubMessage;      // 0x20
};

// 0x000000014072F080
SubMessage_14072F080* sub_000000014072F080(Message_14072F080* pThis)
{
    pThis->dwHasBits |= 2;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(0x30, 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_14072F080 : nullptr;
    }
    return pThis->pSubMessage;
}
