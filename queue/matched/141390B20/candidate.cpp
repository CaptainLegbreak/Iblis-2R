#include "D2R/Allocator.h"

struct Object_14138E270
{
    virtual bool Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual ~Object_14138E270() {}
};

struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710
struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210

struct Node_140545710;
struct Map_140545710
{
    unsigned long long nBuckets;
    Node_140545710** ppBuckets;
    char unk10[0x10];

    ~Map_140545710() { sub_0000000140545710(this); }
};

struct Object_141390B20 : Object_14138E270
{
    bool Slot0() override;   // 0x00000001413911B0
    void Slot1() override;   // 0x00000001413911F0
    void Slot2() override;   // 0x0000000141391400
    void Slot3() override;   // 0x0000000141391510
    void Slot4() override;   // 0x00000001413918B0
    void Slot5() override;   // 0x00000001413919C0
    void Slot6() override;   // 0x0000000141391D10
    void Slot7() override;   // 0x00000001413911D0

    char unk08[8];
    struct Member
    {
        char data[0x10];
        ~Member() { sub_000000014131F210((Owner_000000014131F210*)this); }
    } tMember;
    bool b20;
    bool bDirty;
    int nCount;
    Map_140545710 tFirst;
    Map_140545710 tSecond;
    Map_140545710 tThird;

    Object_141390B20();
    ~Object_141390B20() override {}
};

// Emit the derived vtable and scalar deleting destructor.
Object_141390B20::Object_141390B20() {}

// 0x0000000141390B20 thunk vdtor:Object_141390B20
