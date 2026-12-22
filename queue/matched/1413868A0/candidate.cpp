#include "D2R/Allocator.h"
#include <intrin.h>

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1413868A0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1413868A0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_1413868A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_1413868A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Owner_141394690;
void sub_0000000141394690(Owner_141394690* pThis, unsigned long long nKey);   // 0x0000000141394690
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710
struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

struct MemberA_1413868A0
{
    char data[0x28];

    __forceinline ~MemberA_1413868A0() { Member_140079D20((D2BucketTable*)this); }
};
struct MemberB_1413868A0
{
    char data[0x28];

    __forceinline ~MemberB_1413868A0() { sub_0000000140095510((Map_140095510*)this); }
};
struct MemberC_1413868A0
{
    char data[0x28];

    __forceinline ~MemberC_1413868A0() { sub_0000000140545710((Map_140545710*)this); }
};
struct MemberD_1413868A0
{
    char data[0x20];

    __forceinline ~MemberD_1413868A0() { sub_0000000140069240((Map_140069240*)this); }
};
struct Host_1413868A0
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
// An id registered with a host until it is destroyed.
struct Registration_1413868A0
{
    int nId;                                // 0x00
    Host_1413868A0* pHost;                  // 0x08

    __forceinline ~Registration_1413868A0() { pHost->Remove(nId); }
};
struct ThirdBase_1413868A0
{
    int nId;                                // 0x18
    Host_1413868A0* pHost;                  // 0x20

    virtual ~ThirdBase_1413868A0() { (*(Host_1413868A0* volatile*)&pHost)->Remove(*(int volatile*)&nId); }
};
// Two registrations: the compiler puts the base with a vtable first.
struct __declspec(novtable) Registrations_1413868A0 : Registration_1413868A0, ThirdBase_1413868A0
{
    ~Registrations_1413868A0() override {}
};
struct __declspec(novtable) SecondBase_1413868A0
{
    virtual ~SecondBase_1413868A0() {}
};
extern const char g_000000014178BE90[];   // 0x000000014178BE90
struct MemberV_1413868A0
{
    // non-original: written and read as volatile so that the next base's member loads stay below this store
    const void* volatile pVtbl;
    void* p;

    __forceinline ~MemberV_1413868A0() { pVtbl = g_000000014178BE90; }
};

struct Base_1413868A0
{
    virtual ~Base_1413868A0() {}
};
struct Object_1413868A0 : Base_1413868A0, SecondBase_1413868A0, Registrations_1413868A0
{
    char unk0x038[0x18];
    Owner_141394690* pOwner;                // 0x050
    MemberV_1413868A0 t058;                 // 0x058
    MemberA_1413868A0 t068;                 // 0x068
    char unk0x090[8];
    String_1413868A0 t098;                  // 0x098
    MemberA_1413868A0 t0C0;                 // 0x0C0
    MemberB_1413868A0 t0E8;                 // 0x0E8
    char unk0x110[0x10];
    Vector_1413868A0 t120;                  // 0x120
    MemberC_1413868A0 t138;                 // 0x138
    MemberD_1413868A0 t160;                 // 0x160

    Object_1413868A0();
    ~Object_1413868A0() override { sub_0000000141394690(pOwner, (unsigned long long)static_cast<SecondBase_1413868A0*>(this)); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1413868A0::Object_1413868A0() {}

// 0x00000001413868A0 thunk vdtor:Object_1413868A0
