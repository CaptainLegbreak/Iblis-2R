#include "D2R/Allocator.h"
#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141758678[];   // 0x0000000141758678
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with four strings and a flag.
struct Msg_14081B040
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pA;          // 0x18
    ProtoString_1413B9650* pB;          // 0x20
    ProtoString_1413B9650* pC;          // 0x28
    ProtoString_1413B9650* pD;          // 0x30
    bool bFlag;                         // 0x38

    Msg_14081B040() : pVtbl(g_0000000141758678), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        pA = pEmpty;
        pB = pEmpty;
        pC = pEmpty;
        pD = pEmpty;
        bFlag = false;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

// Creates a new message with the default allocator; null when the allocation fails.
// 0x000000014081B040
Msg_14081B040* sub_000000014081B040()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_14081B040), 0x10);
    return pMemory ? new (pMemory) Msg_14081B040() : 0;
}
