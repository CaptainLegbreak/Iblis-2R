#include "D2R/Allocator.h"

extern const char g_00000001417F0ED0[];   // 0x00000001417F0ED0
// iblis: differs this unit's own view of the types; same registers and sizes

struct SubMessage_1411B4BC0
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned char aHasBits[8];              // 0x10  the has-bits, then the cached size
    bool b18;                               // 0x18
    bool b19;                               // 0x19

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_1411B4BC0()
    {
        pVtbl = g_00000001417F0ED0;
        pUnknownFields = nullptr;
        for (int i = 0; i < 8; ++i)
            aHasBits[i] = 0;
        b18 = true;
        b19 = true;
    }
};

struct Message_1411B4BC0
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0xC];
    SubMessage_1411B4BC0* pSubMessage;     // 0x20
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x00000001411B4BC0
SubMessage_1411B4BC0* sub_00000001411B4BC0(Message_1411B4BC0* pThis)
{
    pThis->dwHasBits |= 2;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_1411B4BC0), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_1411B4BC0() : nullptr;
    }
    return pThis->pSubMessage;
}
