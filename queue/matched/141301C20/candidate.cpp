#include "D2R/Allocator.h"

struct Object_1412FF370
{
    virtual bool Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual ~Object_1412FF370() {}
};

struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);   // 0x00000001404D6EC0
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60

struct Node_1404D6EC0;
struct Map_1404D6EC0
{
    unsigned long long nBuckets;
    Node_1404D6EC0** ppBuckets;
    char unk10[0x10];

    ~Map_1404D6EC0() { sub_00000001404D6EC0(this); }
};

struct Object_141301C20 : Object_1412FF370
{
    bool Slot0() override;   // 0x00000001413022B0
    void Slot1() override;   // 0x00000001413022F0
    void Slot2() override;   // 0x0000000141302500
    void Slot3() override;   // 0x0000000141302610
    void Slot4() override;   // 0x00000001413029B0
    void Slot5() override;   // 0x0000000141302AC0
    void Slot6() override;   // 0x0000000141302E10
    void Slot7() override;   // 0x00000001413022D0

    char unk08[8];
    struct Member
    {
        char data[0x10];
        ~Member() { sub_0000000141298C60((Owner_0000000141298C60*)this); }
    } tMember;
    bool b20;
    bool bDirty;
    int nCount;
    Map_1404D6EC0 tFirst;
    Map_1404D6EC0 tSecond;
    Map_1404D6EC0 tThird;

    Object_141301C20();
    ~Object_141301C20() override {}
};

// Emit the derived vtable and scalar deleting destructor.
Object_141301C20::Object_141301C20() {}

// 0x0000000141301C20 thunk vdtor:Object_141301C20
