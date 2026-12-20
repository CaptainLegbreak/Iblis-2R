#include "D2R/Allocator.h"

extern const char g_000000014174D438[];   // 0x000000014174D438

struct UnknownFieldSet_140140D30
{
    void* pFields;
    UnknownFieldSet_140140D30() : pFields(nullptr) {}
};

struct RepeatedField_140140D30
{
    void* pFirst;
    void* pSecond;
    RepeatedField_140140D30() : pFirst(nullptr), pSecond(nullptr) {}
};

struct Msg_0000000140733420;
void sub_00000001407333C0(Msg_0000000140733420* pThis);   // 0x00000001407333C0

// A generated protobuf (2.x) message, 0x98 bytes.
struct Msg_0000000140733420
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_140140D30 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* p18;
    RepeatedField_140140D30 tFirst;            // 0x20
    char aUnk30[0x18];
    RepeatedField_140140D30 tSecond;           // 0x48
    RepeatedField_140140D30 tThird;            // 0x58
    char aUnk68[0x30];

    Msg_0000000140733420()
        : pVtbl(g_000000014174D438)
    {
        sub_00000001407333C0(this);
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140140D30
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x2C];
    Msg_0000000140733420* pSub;   // 0x40
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000140140D30
Msg_0000000140733420* sub_0000000140140D30(Owner_140140D30* pThis)
{
    pThis->nHasBits |= 0x8;
    if (pThis->pSub == 0)
        pThis->pSub = new Msg_0000000140733420;
    return pThis->pSub;
}
