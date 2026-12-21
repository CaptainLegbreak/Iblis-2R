// 0x000000014124E4F0  New(): allocates and constructs a generated protobuf (2.x) message of 0x50 bytes with a
// string field (shared empty string), two scalar fields, a repeated field and one more scalar.

#include "D2R/Allocator.h"
#include <cstring>

extern const char g_00000001417E5868[];   // 0x00000001417E5868

struct ProtoString_1413B9650;

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline const ProtoString_1413B9650& GetEmptyStringAlreadyInited_14124E4F0()
{
    return *g_0000000141DEAF58;
}

// GetEmptyString(): makes sure the shared empty string exists.
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

struct UnknownFieldSet_14124E4F0
{
    void* pFields;
    UnknownFieldSet_14124E4F0() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_14124E4F0
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_14124E4F0()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x50 bytes.
struct Message_14124E4F0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_14124E4F0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_1413B9650* p18;                // 0x18
    unsigned long long n20;                    // 0x20
    unsigned long long n28;                    // 0x28
    Repeated_14124E4F0 tRepeated30;            // 0x30
    unsigned long long n48;                    // 0x48

    Message_14124E4F0()
        : pVtbl(g_00000001417E5868)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        p18 = const_cast<ProtoString_1413B9650*>(&GetEmptyStringAlreadyInited_14124E4F0());
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        n28 = 0;
        n48 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// 0x000000014124E4F0
Message_14124E4F0* sub_000000014124E4F0(const Message_14124E4F0* pThis)
{
    return new Message_14124E4F0;
}
