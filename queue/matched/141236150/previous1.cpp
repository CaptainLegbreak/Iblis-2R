#include "D2R/Allocator.h"

extern const char g_00000001417E2A40[];   // 0x00000001417E2A40

struct SubMessage_141236150
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned char aHasBits[8];              // 0x10  the has-bits, then the cached size
    unsigned long long n18;                 // 0x18
    unsigned char a20[4];   // 0x20
    bool b24;                               // 0x24
    bool b25;                               // 0x25
    bool b26;                               // 0x26

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_141236150()
    {
        pVtbl = g_00000001417E2A40;
        pUnknownFields = nullptr;
        for (int i = 0; i < 8; ++i)
            aHasBits[i] = 0;
        n18 = 0;
        for (int i = 0; i < 4; ++i)
            a20[i] = 0;
        b24 = false;
        b25 = false;
        b26 = false;
    }
};

struct Message_141236150
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0xC];
    SubMessage_141236150* pSubMessage;     // 0x20
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x0000000141236150
SubMessage_141236150* sub_0000000141236150(Message_141236150* pThis)
{
    pThis->dwHasBits |= 4;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_141236150), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_141236150() : nullptr;
    }
    return pThis->pSubMessage;
}
