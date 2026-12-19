#include "D2R/Allocator.h"
// Ported by tools/clone_port.py from the verified 0x000000014118A5D0 (sub_000000014118A5D0): the same code once relocations are masked.
#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014174E958[];   // 0x000000014174E958
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// A protobuf message with a string and an int field.
struct Msg_000000014118A5D0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pName;       // 0x18
    int nValue;                         // 0x20

    Msg_000000014118A5D0() : pVtbl(g_000000014174E958), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pName = pEmpty;
        nValue = 0;
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x000000014073EEA0
Msg_000000014118A5D0* sub_000000014073EEA0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_000000014118A5D0), 0x10);
    return pMemory ? new (pMemory) Msg_000000014118A5D0() : 0;
}
