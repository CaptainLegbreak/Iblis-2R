#include "D2R/Allocator.h"

extern const char g_00000001417D4E60[];   // 0x00000001417D4E60

struct SubMessage_14123AE10
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned char aHasBits[8];              // 0x10  the has-bits, then the cached size
    bool b18;                               // 0x18

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_14123AE10()
    {
        pVtbl = g_00000001417D4E60;
        pUnknownFields = nullptr;
        for (int i = 0; i < 8; ++i)
            aHasBits[i] = 0;
        b18 = false;
    }
};

struct Message_14123AE10
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x4];
    SubMessage_14123AE10* pSubMessage;     // 0x18
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x000000014123AE10
SubMessage_14123AE10* sub_000000014123AE10(Message_14123AE10* pThis)
{
    pThis->dwHasBits |= 1;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_14123AE10), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_14123AE10() : nullptr;
    }
    return pThis->pSubMessage;
}
