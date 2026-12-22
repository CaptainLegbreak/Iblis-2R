#include "D2R/Allocator.h"

extern const char g_00000001417CC018[];   // 0x00000001417CC018

struct SubMessage_1410E8610
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned char aHasBits[8];              // 0x10  the has-bits, then the cached size
    unsigned long long n18;                 // 0x18

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_1410E8610()
    {
        pVtbl = g_00000001417CC018;
        pUnknownFields = nullptr;
        for (int i = 0; i < 8; ++i)
            aHasBits[i] = 0;
        n18 = 0;
    }
};

struct Message_1410E8610
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x14];
    SubMessage_1410E8610* pSubMessage;     // 0x28
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x00000001410E8610
SubMessage_1410E8610* sub_00000001410E8610(Message_1410E8610* pThis)
{
    pThis->dwHasBits |= 8;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_1410E8610), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_1410E8610() : nullptr;
    }
    return pThis->pSubMessage;
}
