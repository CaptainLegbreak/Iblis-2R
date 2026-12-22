#include "D2R/Allocator.h"

extern const char g_00000001417CEAF0[];   // 0x00000001417CEAF0
// iblis: differs this unit's own view of the types; same registers and sizes

struct SubMessage_14119A0F0
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned char aHasBits[8];              // 0x10  the has-bits, then the cached size
    bool b18;                               // 0x18
    bool b19;                               // 0x19

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_14119A0F0()
    {
        pVtbl = g_00000001417CEAF0;
        pUnknownFields = nullptr;
        for (int i = 0; i < 8; ++i)
            aHasBits[i] = 0;
        b18 = false;
        b19 = false;
    }
};

struct Message_14119A0F0
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x24];
    SubMessage_14119A0F0* pSubMessage;     // 0x38
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x000000014119A0F0
SubMessage_14119A0F0* sub_000000014119A0F0(Message_14119A0F0* pThis)
{
    pThis->dwHasBits |= 0x10;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_14119A0F0), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_14119A0F0() : nullptr;
    }
    return pThis->pSubMessage;
}
