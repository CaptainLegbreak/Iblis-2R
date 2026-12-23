#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140821320();   // 0x0000000140821320
void sub_0000000140820280();   // 0x0000000140820280
struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210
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
struct Function_14130D1A0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_14130D1A0()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Object_14138D370;
void sub_000000014138D370(Object_14138D370* pThis);   // 0x000000014138D370

struct MemberA_14130D1A0
{
    char data[0x120];

    __forceinline ~MemberA_14130D1A0() { sub_000000014138D370((Object_14138D370*)this); }
};
struct MemberB_14130D1A0
{
    char data[0x20];

    __forceinline ~MemberB_14130D1A0() { Member_140079D20((D2BucketTable*)this); }
};
struct MemberC_14130D1A0
{
    char data[0x10];

    __forceinline ~MemberC_14130D1A0() { sub_000000014131F210((Owner_000000014131F210*)((void*)this)); }
};
struct Vector_14130D1A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[8];                        // 0x18

    __forceinline ~Vector_14130D1A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct __declspec(novtable) SecondBase_14130D1A0
{
    virtual ~SecondBase_14130D1A0() {}
};
struct Base_14130D1A0
{
    virtual ~Base_14130D1A0() {}
};
struct Object_14130D1A0 : Base_14130D1A0, SecondBase_14130D1A0
{
    MemberA_14130D1A0 t010;                 // 0x010
    MemberB_14130D1A0 t130;                 // 0x130
    Vector_14130D1A0 t150;                  // 0x150
    MemberC_14130D1A0 t170;                 // 0x170
    MemberC_14130D1A0 t180;                 // 0x180
    MemberC_14130D1A0 t190;                 // 0x190
    Function_14130D1A0 t1A0;                // 0x1A0

    Object_14130D1A0();
    ~Object_14130D1A0() override { sub_0000000140821320(); sub_0000000140820280(); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14130D1A0::Object_14130D1A0() {}

// 0x000000014130D1A0 thunk vdtor:Object_14130D1A0
