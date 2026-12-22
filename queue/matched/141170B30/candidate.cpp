#include "D2R/Allocator.h"

extern const char g_00000001417CAD18[];   // 0x00000001417CAD18

struct SubMessage_141170B30
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned long long qwHasBits;           // 0x10  the has-bits, then the cached size
    unsigned char a18[4];                   // 0x18
    int n1C;                                // 0x1C

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_141170B30()
    {
        pVtbl = g_00000001417CAD18;
        pUnknownFields = nullptr;
        qwHasBits = 0;
        for (int i = 0; i < 4; ++i)
            a18[i] = 0;
        n1C = 1;
    }
};

struct Message_141170B30
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0xC];
    SubMessage_141170B30* pSubMessage;     // 0x20
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x0000000141170B30
SubMessage_141170B30* sub_0000000141170B30(Message_141170B30* pThis)
{
    pThis->dwHasBits |= 2;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_141170B30), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_141170B30() : nullptr;
    }
    return pThis->pSubMessage;
}
