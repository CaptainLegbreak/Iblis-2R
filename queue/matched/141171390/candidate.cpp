#include "D2R/Allocator.h"

extern const char g_00000001417CB4D0[];   // 0x00000001417CB4D0

struct SubMessage_141171390
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned long long qwHasBits;           // 0x10  the has-bits, then the cached size
    unsigned char a18[4];                   // 0x18

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_141171390()
    {
        pVtbl = g_00000001417CB4D0;
        pUnknownFields = nullptr;
        qwHasBits = 0;
        for (int i = 0; i < 4; ++i)
            a18[i] = 0;
    }
};

struct Message_141171390
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x4C];
    SubMessage_141171390* pSubMessage;     // 0x60
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x0000000141171390
SubMessage_141171390* sub_0000000141171390(Message_141171390* pThis)
{
    pThis->dwHasBits |= 0x8000;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_141171390), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_141171390() : nullptr;
    }
    return pThis->pSubMessage;
}
