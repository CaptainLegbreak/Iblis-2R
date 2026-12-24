#include "D2R/Allocator.h"
#include <cstring>

extern void* g_00000001417EB598[];   // 0x00000001417EB598
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct UnknownFieldSet_1411291E0
{
    void* pFields;
    UnknownFieldSet_1411291E0() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x30 bytes.
struct Message_1411291E0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1411291E0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_1413B9650* p18;                // 0x18
    void* p20;                                 // 0x20
    void* p28;                                 // 0x28

    Message_1411291E0()
        : pVtbl(g_00000001417EB598)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = pEmpty;
        p20 = 0;
        p28 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_1411291E0
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;      // 0x10
    unsigned char pad14[0x1c];
    Message_1411291E0* pSub;    // 0x30
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x00000001411291E0
Message_1411291E0* sub_00000001411291E0(Owner_1411291E0* pThis)
{
    pThis->nHasBits |= 0x10;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_1411291E0;
    return pThis->pSub;
}
