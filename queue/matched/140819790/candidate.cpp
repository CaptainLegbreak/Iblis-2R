#include "D2R/Allocator.h"
#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141758548[];   // 0x0000000141758548
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with one string field.
struct Msg_0000000140819790
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pName;       // 0x18

    Msg_0000000140819790() : pVtbl(g_0000000141758548), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pName = pEmpty;
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x0000000140819790
Msg_0000000140819790* sub_0000000140819790()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_0000000140819790), 0x10);
    return pMemory ? new (pMemory) Msg_0000000140819790() : 0;
}
