#include "D2R/Allocator.h"

extern const char g_00000001417CAC80[];   // 0x00000001417CAC80

struct SubMessage_141170780
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned long long qwHasBits;           // 0x10  the has-bits, then the cached size
    unsigned char a18[4];                   // 0x18
    bool b1C;                               // 0x1C

    // non-original: a field cleared byte by byte, which makes the compiler store every zero as an immediate, as the original does.
    SubMessage_141170780()
    {
        pVtbl = g_00000001417CAC80;
        pUnknownFields = nullptr;
        qwHasBits = 0;
        for (int i = 0; i < 4; ++i)
            a18[i] = 0;
        b1C = false;
    }
};

struct Message_141170780
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x24];
    SubMessage_141170780* pSubMessage;     // 0x38
};

// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
// 0x0000000141170780
SubMessage_141170780* sub_0000000141170780(Message_141170780* pThis)
{
    pThis->dwHasBits |= 0x10;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(SubMessage_141170780), 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_141170780() : nullptr;
    }
    return pThis->pSubMessage;
}
