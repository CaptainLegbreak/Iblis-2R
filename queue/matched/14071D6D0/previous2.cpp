#include "D2R/Allocator.h"
#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014174A0A0[];   // 0x000000014174A0A0
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with three string fields and a bool.
struct Msg_000000014071D6D0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pA;          // 0x18
    ProtoString_1413B9650* pB;          // 0x20
    ProtoString_1413B9650* pC;          // 0x28
    bool bD;                            // 0x30

    Msg_000000014071D6D0() : pVtbl(g_000000014174A0A0), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pA = pEmpty;
        pB = pEmpty;
        pC = pEmpty;
        bD = false;
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x000000014071D6D0
Msg_000000014071D6D0* sub_000000014071D6D0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_000000014071D6D0), 0x10);
    return pMemory ? new (pMemory) Msg_000000014071D6D0() : 0;
}
