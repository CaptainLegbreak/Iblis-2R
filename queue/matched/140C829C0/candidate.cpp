#include "D2R/Allocator.h"
#include <cstring>
#include <new>

typedef unsigned long long size_t;

extern const char g_0000000141751410[];   // 0x0000000141751410

// A protobuf message with four scalar fields.
struct Msg_140C829C0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    int n18;                            // 0x18
    short n1C;                          // 0x1C
    bool b1E;                           // 0x1E
    int n20;                            // 0x20

    Msg_140C829C0() : pVtbl(g_0000000141751410), pMetadata(0)
    {
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        b1E = false;
        n20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Owner_140C829C0
{
    unsigned char pad00[0x10];
    unsigned aHasBits[1];               // 0x10
    unsigned char pad14[0x64];
    Msg_140C829C0* pMessage;            // 0x78
};

// mutable_ accessor: marks the field present and creates the message on first use.
// 0x0000000140C829C0
Msg_140C829C0* sub_0000000140C829C0(Owner_140C829C0* pOwner)
{
    pOwner->aHasBits[0] |= 0x400;
    if (!pOwner->pMessage)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Msg_140C829C0), 0x10);
        pOwner->pMessage = pMemory ? new (pMemory) Msg_140C829C0() : 0;
    }
    return pOwner->pMessage;
}
