#include "D2R/Allocator.h"
#include <cstring>

extern void* g_00000001416FDF70[];   // 0x00000001416FDF70
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct UnknownFieldSet_1410A4AB0
{
    void* pFields;
    UnknownFieldSet_1410A4AB0() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x30 bytes.
struct Message_1410A4AB0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1410A4AB0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_14132B2C0* p18;                // 0x18
    void* p20;                                 // 0x20
    void* p28;                                 // 0x28

    Message_1410A4AB0()
        : pVtbl(g_00000001416FDF70)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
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

struct Owner_1410A4AB0
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;      // 0x10
    unsigned char pad14[0x1c];
    Message_1410A4AB0* pSub;    // 0x30
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x00000001410A4AB0
Message_1410A4AB0* sub_00000001410A4AB0(Owner_1410A4AB0* pThis)
{
    pThis->nHasBits |= 0x10;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_1410A4AB0;
    return pThis->pSub;
}
