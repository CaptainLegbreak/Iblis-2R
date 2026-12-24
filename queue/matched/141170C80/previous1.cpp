#include "D2R/Allocator.h"

extern const char g_00000001417CBC18[];   // 0x00000001417CBC18

struct SubMessage_141170C80
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned long long qwHasBits;           // 0x10  the has-bits, then the cached size
    unsigned char a18[4];                   // 0x18
    bool b1C;                               // 0x1C

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_141170C80()
    {
        pVtbl = g_00000001417CBC18;
        pUnknownFields = nullptr;
        qwHasBits = 0;
        for (int i = 0; i < 4; ++i)
            a18[i] = 0;
        b1C = false;
    }
};

struct Message_141170C80
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x64];
    SubMessage_141170C80* pSubMessage;     // 0x78
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x0000000141170C80
SubMessage_141170C80* sub_0000000141170C80(Message_141170C80* pThis)
{
    pThis->dwHasBits |= 0x40;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_141170C80), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_141170C80() : nullptr;
    }
    return pThis->pSubMessage;
}
