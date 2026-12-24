#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_00000001407B0200();   // 0x00000001407B0200
void sub_00000001407AF160();   // 0x00000001407AF160
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60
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
struct Function_141287CC0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_141287CC0()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Object_1412FE470;
void sub_00000001412FE470(Object_1412FE470* pThis);   // 0x00000001412FE470

struct MemberA_141287CC0
{
    char data[0x120];

    __forceinline ~MemberA_141287CC0() { sub_00000001412FE470((Object_1412FE470*)this); }
};
struct MemberB_141287CC0
{
    char data[0x20];

    __forceinline ~MemberB_141287CC0() { Member_14006EFD0((D2BucketTable*)this); }
};
struct MemberC_141287CC0
{
    char data[0x10];

    __forceinline ~MemberC_141287CC0() { sub_0000000141298C60((Owner_0000000141298C60*)((void*)this)); }
};
struct Vector_141287CC0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[8];                        // 0x18

    __forceinline ~Vector_141287CC0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct __declspec(novtable) SecondBase_141287CC0
{
    virtual ~SecondBase_141287CC0() {}
};
struct Base_141287CC0
{
    virtual ~Base_141287CC0() {}
};
struct Object_141287CC0 : Base_141287CC0, SecondBase_141287CC0
{
    MemberA_141287CC0 t010;                 // 0x010
    MemberB_141287CC0 t130;                 // 0x130
    Vector_141287CC0 t150;                  // 0x150
    MemberC_141287CC0 t170;                 // 0x170
    MemberC_141287CC0 t180;                 // 0x180
    MemberC_141287CC0 t190;                 // 0x190
    Function_141287CC0 t1A0;                // 0x1A0

    Object_141287CC0();
    ~Object_141287CC0() override { sub_00000001407B0200(); sub_00000001407AF160(); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141287CC0::Object_141287CC0() {}

// 0x0000000141287CC0 thunk vdtor:Object_141287CC0
