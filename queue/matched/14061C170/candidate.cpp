#include "D2R/Allocator.h"
#include <cstring>

extern const char g_0000000141662B08[];   // 0x0000000141662B08
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct UnknownFieldSet_14061C170
{
    void* pFields;
    UnknownFieldSet_14061C170() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_14061C170_30
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_14061C170_30()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x48 bytes.
struct Message_14061C170
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_14061C170 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_14132B2C0* p18;
    ProtoString_14132B2C0* p20;
    void* n28;
    Repeated_14061C170_30 tRepeated30;   // 0x30

    Message_14061C170()
        : pVtbl(g_0000000141662B08)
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
        p20 = pEmpty;
        n28 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_14061C170
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0xC];
    Message_14061C170* pSub;   // 0x20
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x000000014061C170
Message_14061C170* sub_000000014061C170(Owner_14061C170* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_14061C170;
    return pThis->pSub;
}
