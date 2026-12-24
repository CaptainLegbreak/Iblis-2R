#include "D2R/Allocator.h"
#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014174DAD8[];   // 0x000000014174DAD8
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with one 8-byte scalar and two string fields.
struct Msg_0000000140738400
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pFirst;      // 0x18
    ProtoString_1413B9650* pSecond;     // 0x20
    long long nValue;                   // 0x28

    Msg_0000000140738400() : pVtbl(g_000000014174DAD8), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pFirst = pEmpty;
        pSecond = pEmpty;
        nValue = 0;
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x0000000140738400
Msg_0000000140738400* sub_0000000140738400()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_0000000140738400), 0x10);
    return pMemory ? new (pMemory) Msg_0000000140738400() : 0;
}
