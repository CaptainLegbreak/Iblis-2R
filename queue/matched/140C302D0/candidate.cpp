#include "D2R/Allocator.h"
#include <cstring>

extern void* g_00000001417D31F8[];   // 0x00000001417D31F8
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct UnknownFieldSet_140C302D0
{
    void* pFields;
    UnknownFieldSet_140C302D0() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x28 bytes.
struct Message_140C302D0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_140C302D0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    unsigned char pad18[0x8];
    unsigned int n20;
    unsigned char pad24[0x4];

    Message_140C302D0()
        : pVtbl((const char*)g_00000001417D31F8)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140C302D0
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0xC];
    Message_140C302D0* pSub;   // 0x20
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000140C302D0
Message_140C302D0* sub_0000000140C302D0(Owner_140C302D0* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_140C302D0;
    return pThis->pSub;
}
