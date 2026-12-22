#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141388C70
{
    virtual ~RefCount_141388C70();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                Delete();
        }
    }
};
struct SharedPtr_141388C70
{
    void* pObject;                          // 0x00
    RefCount_141388C70* pCount;                     // 0x08

    __forceinline ~SharedPtr_141388C70() { if (pCount) pCount->Release(); }
};

struct Registry_141361150;
void sub_0000000141361150(Registry_141361150* pThis, unsigned long long nKey);   // 0x0000000141361150
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710
struct Map_140C0A4A0;
void sub_0000000140C0A4A0(Map_140C0A4A0* pMap);   // 0x0000000140C0A4A0
void sub_00000001413A53E0(void* pMember);   // 0x00000001413A53E0

struct Object_141388DB0
{
    char data[0x58];

    ~Object_141388DB0();                    // 0x0000000141388DB0
};
struct MemberA_141388C70
{
    char data[0x20];

    __forceinline ~MemberA_141388C70() { Member_140079D20((D2BucketTable*)this); }
};
struct MemberB_141388C70
{
    char data[0x20];

    __forceinline ~MemberB_141388C70() { sub_0000000140545710((Map_140545710*)this); }
};
struct MemberC_141388C70
{
    char data[0x20];

    __forceinline ~MemberC_141388C70() { sub_0000000140C0A4A0((Map_140C0A4A0*)this); }
};
struct MemberD_141388C70
{
    char data[0x1E8];

    __forceinline ~MemberD_141388C70() { sub_00000001413A53E0((void*)this); }
};
struct MemberV_141388C70
{
    virtual ~MemberV_141388C70() {}
    void* p;
};

struct Host_141388C70
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual void Vf5();
    virtual void Vf6();
    virtual void Vf7();
    virtual void Remove(int nId);           // slot 8
};
// Registered with its host under an id until it is destroyed.
struct __declspec(novtable) SecondBase_141388C70
{
    int nId;                                // 0x08
    Host_141388C70* pHost;                  // 0x10

    virtual ~SecondBase_141388C70() { pHost->Remove(nId); }
};
struct Base_141388C70
{
    virtual ~Base_141388C70() {}
};
struct Object_141388C70 : Base_141388C70, SecondBase_141388C70
{
    char unk0x020[8];
    Registry_141361150* pRegistry;          // 0x028
    char unk0x030[8];
    SharedPtr_141388C70 t038;               // 0x038
    Object_141388DB0 t048;                  // 0x048
    MemberD_141388C70 t0A0;                 // 0x0A0
    MemberV_141388C70 t288;                 // 0x288
    MemberA_141388C70 t298;                 // 0x298
    char unk0x2b8[8];
    MemberC_141388C70 t2C0;                 // 0x2C0
    MemberB_141388C70 t2E0;                 // 0x2E0
    MemberA_141388C70 t300;                 // 0x300
    MemberB_141388C70 t320;                 // 0x320

    Object_141388C70();
    ~Object_141388C70() override { sub_0000000141361150(pRegistry, (unsigned long long)static_cast<SecondBase_141388C70*>(this)); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141388C70::Object_141388C70() {}

// 0x0000000141388C70 thunk vdtor:Object_141388C70
