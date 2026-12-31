#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1412F7BF0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1412F7BF0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_1412F7BF0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_1412F7BF0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Owner_141305810;
void sub_0000000141305810(Owner_141305810* pThis, unsigned long long nKey);   // 0x0000000141305810
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);   // 0x00000001404D6EC0
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct MemberA_1412F7BF0
{
    char data[0x28];

    __forceinline ~MemberA_1412F7BF0() { Member_14006EFD0((D2BucketTable*)this); }
};
struct MemberB_1412F7BF0
{
    char data[0x28];

    __forceinline ~MemberB_1412F7BF0() { sub_0000000140084B00((Map_140084B00*)this); }
};
struct MemberC_1412F7BF0
{
    char data[0x28];

    __forceinline ~MemberC_1412F7BF0() { sub_00000001404D6EC0((Map_1404D6EC0*)this); }
};
struct MemberD_1412F7BF0
{
    char data[0x20];

    __forceinline ~MemberD_1412F7BF0() { sub_0000000140063F50((Map_140063F50*)this); }
};
struct Host_1412F7BF0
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
struct Registration_1412F7BF0
{
    int nId;                                // 0x00
    Host_1412F7BF0* pHost;                  // 0x08

    __forceinline ~Registration_1412F7BF0() { pHost->Remove(nId); }
};
struct ThirdBase_1412F7BF0
{
    int nId;                                // 0x18
    Host_1412F7BF0* pHost;                  // 0x20

    virtual ~ThirdBase_1412F7BF0()
    {
        // non-original: a loop that runs once and does nothing; it keeps the two loads below behind the stores before them
        for (int nOnce = 1; nOnce; --nOnce) {}
        pHost->Remove(nId);
    }
};
// Two registrations: the compiler puts the base with a vtable first.
struct __declspec(novtable) Registrations_1412F7BF0 : Registration_1412F7BF0, ThirdBase_1412F7BF0
{
    ~Registrations_1412F7BF0() override {}
};
struct __declspec(novtable) SecondBase_1412F7BF0
{
    virtual ~SecondBase_1412F7BF0() {}
};
extern const char g_000000014169E980[];   // 0x000000014169E980
struct MemberV_1412F7BF0
{
    const void* pVtbl;
    void* p;

    __forceinline ~MemberV_1412F7BF0() { pVtbl = g_000000014169E980; }
};

struct Base_1412F7BF0
{
    virtual ~Base_1412F7BF0() {}
};
struct Object_1412F7BF0 : Base_1412F7BF0, SecondBase_1412F7BF0, Registrations_1412F7BF0
{
    char unk0x038[0x18];
    Owner_141305810* pOwner;                // 0x050
    MemberV_1412F7BF0 t058;                 // 0x058
    MemberA_1412F7BF0 t068;                 // 0x068
    char unk0x090[0x10];
    String_1412F7BF0 t0A0;                  // 0x0A0
    MemberA_1412F7BF0 t0C8;                 // 0x0C8
    MemberB_1412F7BF0 t0F0;                 // 0x0F0
    char unk0x118[0x10];
    Vector_1412F7BF0 t128;                  // 0x128
    MemberC_1412F7BF0 t140;                 // 0x140
    MemberD_1412F7BF0 t168;                 // 0x168

    Object_1412F7BF0();
    ~Object_1412F7BF0() override { sub_0000000141305810(pOwner, (unsigned long long)static_cast<SecondBase_1412F7BF0*>(this)); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1412F7BF0::Object_1412F7BF0() {}

// 0x00000001412F7BF0 thunk vdtor:Object_1412F7BF0
