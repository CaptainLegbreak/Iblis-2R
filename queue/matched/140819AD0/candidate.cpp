#include "D2R/Allocator.h"
#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_0000000141758478[];   // 0x0000000141758478
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with two string fields, an int and two bools.
struct Msg_140819AD0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    int n18;                            // 0x18
    bool b1C;                           // 0x1C
    bool b1D;                           // 0x1D
    ProtoString_1413B9650* pString20;   // 0x20
    ProtoString_1413B9650* pString28;   // 0x28

    Msg_140819AD0() : pVtbl(g_0000000141758478), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pString20 = pEmpty;
        pString28 = pEmpty;
        n18 = 0;
        b1C = false;
        b1D = false;
    }
};

// Creates a new message with the default allocator.
// 0x0000000140819AD0
Msg_140819AD0* sub_0000000140819AD0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_140819AD0), 0x10);
    Msg_140819AD0* pMsg = 0;
    if (pMemory)
        pMsg = new (pMemory) Msg_140819AD0();
    return pMsg;
}
