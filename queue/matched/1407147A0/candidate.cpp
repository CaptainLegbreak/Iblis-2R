#include "D2R/Allocator.h"
#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417491C0[];   // 0x00000001417491C0
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// A protobuf message with one string and two cleared pointers.
struct Msg_1407147A0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    ProtoString_1413B9650* pText;       // 0x28

    Msg_1407147A0() : pVtbl(g_00000001417491C0), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        pText = pEmpty;
        p18 = 0;
        p20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

// Creates a new message with the default allocator; null when the allocation fails.
// 0x00000001407147A0
Msg_1407147A0* sub_00000001407147A0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_1407147A0), 0x10);
    return pMemory ? new (pMemory) Msg_1407147A0() : 0;
}
