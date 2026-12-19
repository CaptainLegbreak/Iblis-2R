#include "D2R/Allocator.h"
// Creates a new, empty message of this type on the default allocator (the type's New()).
#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417519F0[];   // 0x00000001417519F0
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with a string, a pointer and an int.
struct Msg_0000000140758500
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    void* pChild;                           // 0x20
    int nValue;                             // 0x28

    Msg_0000000140758500() : pVtbl(g_00000001417519F0), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pName = pEmpty;
        nValue = 0;
        pChild = 0;
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x0000000140758500
Msg_0000000140758500* sub_0000000140758500()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_0000000140758500), 0x10);
    return pMemory ? new (pMemory) Msg_0000000140758500() : 0;
}
