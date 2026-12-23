#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141368B20
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_141368B20()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Held_140064BE0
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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_141368B20
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_141368B20()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};
struct MemberV_141368B20
{
    virtual ~MemberV_141368B20() {}
    void* p;
};

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210

struct MemberA_141368B20
{
    char data[0x28];

    __forceinline ~MemberA_141368B20() { Member_140079D20((D2BucketTable*)this); }
};
struct MemberB_141368B20
{
    char data[0x10];

    __forceinline ~MemberB_141368B20() { sub_000000014131F210((Owner_000000014131F210*)((void*)this)); }
};
struct Base_141368B20
{
    virtual ~Base_141368B20() {}
};
struct Object_141368B20 : Base_141368B20
{
    char unk0x008[0x18];
    MemberV_141368B20 t020;                 // 0x20
    MemberA_141368B20 t030;                 // 0x30
    Function_141368B20 t058;                // 0x58
    String_141368B20 t080;                  // 0x80
    MemberB_141368B20 t0A8;                 // 0xA8
    Function_141368B20 t0B8;                // 0xB8

    Object_141368B20();
    ~Object_141368B20() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141368B20::Object_141368B20() {}

// 0x0000000141368B20 thunk vdtor:Object_141368B20
