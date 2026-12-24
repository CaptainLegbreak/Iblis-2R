#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1412DA150
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1412DA150()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Held_14005FCE0
{
    virtual void Destroy(int nFlags);
};
struct Tagged14005F1C0
{
    union
    {
        unsigned long long nValue;          // the held object's address, bit 0 set when it is on the heap
        unsigned char bHeap : 1;
    };
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_1412DA150
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_1412DA150()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};
struct MemberV_1412DA150
{
    virtual ~MemberV_1412DA150() {}
    void* p;
};

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60

struct MemberA_1412DA150
{
    char data[0x28];

    __forceinline ~MemberA_1412DA150() { Member_14006EFD0((D2BucketTable*)this); }
};
struct MemberB_1412DA150
{
    char data[0x10];

    __forceinline ~MemberB_1412DA150() { sub_0000000141298C60((Owner_0000000141298C60*)((void*)this)); }
};
struct Base_1412DA150
{
    virtual ~Base_1412DA150() {}
};
struct Object_1412DA150 : Base_1412DA150
{
    char unk0x008[0x18];
    MemberV_1412DA150 t020;                 // 0x20
    MemberA_1412DA150 t030;                 // 0x30
    Function_1412DA150 t058;                // 0x58
    String_1412DA150 t080;                  // 0x80
    MemberB_1412DA150 t0A8;                 // 0xA8
    Function_1412DA150 t0B8;                // 0xB8

    Object_1412DA150();
    ~Object_1412DA150() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1412DA150::Object_1412DA150() {}

// 0x00000001412DA150 thunk vdtor:Object_1412DA150
