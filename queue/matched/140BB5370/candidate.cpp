#include "D2R/Allocator.h"
#include <cstring>

extern void* g_00000001416E5C08[];   // 0x00000001416E5C08
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct UnknownFieldSet_140BB5370
{
    void* pFields;
    UnknownFieldSet_140BB5370() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x28 bytes.
struct Message_140BB5370
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_140BB5370 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    unsigned char pad18[0x8];
    unsigned int n20;
    unsigned char pad24[0x4];

    Message_140BB5370()
        : pVtbl((const char*)g_00000001416E5C08)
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

struct Owner_140BB5370
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0xC];
    Message_140BB5370* pSub;   // 0x20
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000140BB5370
Message_140BB5370* sub_0000000140BB5370(Owner_140BB5370* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_140BB5370;
    return pThis->pSub;
}
