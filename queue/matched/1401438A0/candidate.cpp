#include "D2R/Allocator.h"


struct UnknownFieldSet_1401438A0
{
    void* pFields;
    UnknownFieldSet_1401438A0() : pFields(nullptr) {}
};

struct RepeatedField_1401438A0
{
    void* pFirst;
    void* pSecond;
    RepeatedField_1401438A0() : pFirst(nullptr), pSecond(nullptr) {}
};

struct Msg_00000001406C3720;
void sub_00000001406C36C0(Msg_00000001406C3720* pThis);   // 0x00000001406C36C0

// A generated protobuf (2.x) message, 0x98 bytes.
struct Msg_00000001406C3720
{
    virtual void Slot0();   // 0x00000001406C3550
    virtual void Slot1();   // 0x00000001409EFB30
    virtual void Slot2();   // 0x00000001406C3720
    virtual void Clear();   // 0x00000001406C37B0
    virtual void Slot4();   // 0x00000001400979B0
    virtual void Slot5();   // 0x00000001409EFB90
    virtual void Slot6();   // 0x00000001409EF950
    virtual void MergePartialFromCodedStream();   // 0x00000001406C38A0
    virtual void ByteSize();   // 0x00000001406C5160
    virtual void SerializeWithCachedSizes();   // 0x00000001406C4680
    virtual void SerializeWithCachedSizesToArray();   // 0x00000001406C4C00
    virtual void Slot11();   // 0x00000001406A2180
    virtual void Slot12();   // 0x00000001406A3350
    virtual void MergeFrom();   // 0x00000001406C5870
    virtual void Slot14();   // 0x00000001409EFC50
    virtual void Slot15();   // 0x00000001409EFE60
    virtual void Slot16();   // 0x00000001406A2A60
    virtual void Slot17();   // 0x00000001406A2160
    virtual void GetMetadata();   // 0x00000001406C5E40

    UnknownFieldSet_1401438A0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* p18;
    RepeatedField_1401438A0 tFirst;            // 0x20
    char aUnk30[0x18];
    RepeatedField_1401438A0 tSecond;           // 0x48
    RepeatedField_1401438A0 tThird;            // 0x58
    char aUnk68[0x30];

    Msg_00000001406C3720()
    {
        sub_00000001406C36C0(this);
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_1401438A0
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0xC];
    Msg_00000001406C3720* pSub;   // 0x20
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x00000001401438A0
Msg_00000001406C3720* sub_00000001401438A0(Owner_1401438A0* pThis)
{
    pThis->nHasBits |= 2;
    if (pThis->pSub == 0)
        pThis->pSub = new Msg_00000001406C3720;
    return pThis->pSub;
}
