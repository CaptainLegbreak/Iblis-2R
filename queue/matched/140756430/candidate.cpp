#include "D2R/Allocator.h"
#include <cstring>

extern const char g_0000000141751600[];   // 0x0000000141751600
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

struct UnknownFieldSet_140756430
{
    void* pFields;
    UnknownFieldSet_140756430() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x38 bytes.
struct Message_140756430
{
    const void* pVtbl;   // 0x00
    UnknownFieldSet_140756430 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];   // 0x10
    int nCachedSize;   // 0x14
    int n18;   // 0x18
    int n1C;   // 0x1C
    ProtoString_1413B9650* pString20;   // 0x20
    long long n28;   // 0x28
    int n30;   // 0x30
    char aPad34[0x4];

    Message_140756430()
        : pVtbl(g_0000000141751600)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        pString20 = g_0000000141DEAF58;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n28 = 0;
        n30 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// New(): a fresh message from the default allocator.
// 0x0000000140756430
Message_140756430* sub_0000000140756430(const Message_140756430* pPrototype)
{
    return new Message_140756430;
}
