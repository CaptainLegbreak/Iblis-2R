#include "D2R/Allocator.h"

extern const char g_00000001417CAC80[];   // 0x00000001417CAC80

struct SubMessage_14120B010
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned long long qwHasBits;           // 0x10  the has-bits, then the cached size
    unsigned char a18[4];                   // 0x18
    bool b1C;                               // 0x1C

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_14120B010()
    {
        pVtbl = g_00000001417CAC80;
        pUnknownFields = nullptr;
        qwHasBits = 0;
        for (int i = 0; i < 4; ++i)
            a18[i] = 0;
        b1C = false;
    }
};

struct Message_14120B010
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x14];
    SubMessage_14120B010* pSubMessage;     // 0x28
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x000000014120B010
SubMessage_14120B010* sub_000000014120B010(Message_14120B010* pThis)
{
    pThis->dwHasBits |= 4;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_14120B010), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_14120B010() : nullptr;
    }
    return pThis->pSubMessage;
}
