#include "D2R/Allocator.h"

extern const char g_00000001417528D0[];   // 0x00000001417528D0

struct SubMessage_14075D3C0
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned char aHasBits[8];              // 0x10  the has-bits, then the cached size
    unsigned long long n18;                 // 0x18
    unsigned char a20[4];   // 0x20
    bool b24;                               // 0x24

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_14075D3C0()
    {
        pVtbl = g_00000001417528D0;
        pUnknownFields = nullptr;
        for (int i = 0; i < 8; ++i)
            aHasBits[i] = 0;
        n18 = 0;
        for (int i = 0; i < 4; ++i)
            a20[i] = 0;
        b24 = false;
    }
};

struct Message_14075D3C0
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x3C];
    SubMessage_14075D3C0* pSubMessage;     // 0x50
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x000000014075D3C0
SubMessage_14075D3C0* sub_000000014075D3C0(Message_14075D3C0* pThis)
{
    pThis->dwHasBits |= 0x80;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_14075D3C0), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_14075D3C0() : nullptr;
    }
    return pThis->pSubMessage;
}
