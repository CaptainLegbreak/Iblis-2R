#include "D2R/Allocator.h"
#include <cstring>

extern const char g_00000001416655A8[];   // 0x00000001416655A8
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct UnknownFieldSet_140CE0E50
{
    void* pFields;
    UnknownFieldSet_140CE0E50() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x30 bytes.
struct Message_140CE0E50
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_140CE0E50 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_14132B2C0* p18;
    unsigned int n20;
    unsigned int n24;
    unsigned int n28;
    unsigned int n2C;

    Message_140CE0E50()
        : pVtbl(g_00000001416655A8)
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
        n20 = 0;
        n24 = 0;
        n28 = 0;
        n2C = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140CE0E50
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0xC];
    Message_140CE0E50* pSub;   // 0x20
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000140CE0E50
Message_140CE0E50* sub_0000000140CE0E50(Owner_140CE0E50* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_140CE0E50;
    return pThis->pSub;
}
