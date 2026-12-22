#include "D2R/Allocator.h"


struct UnknownFieldSet_140172040
{
    void* pFields;
    UnknownFieldSet_140172040() : pFields(nullptr) {}
};

struct RepeatedField_140172040
{
    void* pFirst;
    void* pSecond;
    RepeatedField_140172040() : pFirst(nullptr), pSecond(nullptr) {}
};

struct Msg_0000000140733420;
void sub_00000001407333C0(Msg_0000000140733420* pThis);   // 0x00000001407333C0

// A generated protobuf (2.x) message, 0x98 bytes.
struct Msg_0000000140733420
{
    virtual void Slot0();   // 0x0000000140733250
    virtual void Slot1();   // 0x0000000140A69840
    virtual void Slot2();   // 0x0000000140733420
    virtual void Clear();   // 0x00000001407334B0
    virtual void Slot4();   // 0x00000001400A8580
    virtual void Slot5();   // 0x0000000140A698A0
    virtual void Slot6();   // 0x0000000140A69660
    virtual void Slot7();   // 0x00000001407335A0
    virtual void Slot8();   // 0x0000000140734E60
    virtual void Slot9();   // 0x0000000140734380
    virtual void Slot10();   // 0x0000000140734900
    virtual void Slot11();   // 0x0000000140711E80
    virtual void Slot12();   // 0x0000000140713050
    virtual void MergeFrom();   // 0x0000000140735570
    virtual void Slot14();   // 0x0000000140A69960
    virtual void Slot15();   // 0x0000000140A69B70
    virtual void Slot16();   // 0x0000000140712760
    virtual void Slot17();   // 0x0000000140711E60
    virtual void Slot18();   // 0x0000000140735B40

    UnknownFieldSet_140172040 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* p18;
    RepeatedField_140172040 tFirst;            // 0x20
    char aUnk30[0x18];
    RepeatedField_140172040 tSecond;           // 0x48
    RepeatedField_140172040 tThird;            // 0x58
    char aUnk68[0x30];

    Msg_0000000140733420()
    {
        sub_00000001407333C0(this);
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140172040
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0xC];
    Msg_0000000140733420* pSub;   // 0x20
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000140172040
Msg_0000000140733420* sub_0000000140172040(Owner_140172040* pThis)
{
    pThis->nHasBits |= 2;
    if (pThis->pSub == 0)
        pThis->pSub = new Msg_0000000140733420;
    return pThis->pSub;
}
