#include "D2R/Allocator.h"
#include <intrin.h>

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1412DE110
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1412DE110()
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
struct Function_1412DE110
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_1412DE110()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};
struct Host_1412DE110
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
struct SecondBase_1412DE110
{
    int nId;                                // 0x08
    Host_1412DE110* pHost;                  // 0x10

    virtual ~SecondBase_1412DE110() { (*(Host_1412DE110* volatile*)&pHost)->Remove(*(int volatile*)&nId); } 
};
extern const char g_0000000141670118[];   // 0x0000000141670118
struct MemberV_1412DE110
{
    // non-original: written and read as volatile so that the next base's member loads stay below this store
    const void* volatile pVtbl;
    void* p;

    __forceinline ~MemberV_1412DE110() { pVtbl = g_0000000141670118; }
};

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct Message_141370340
{
    char data[0x48];

    ~Message_141370340();                   // 0x0000000141370340
};
struct MemberA_1412DE110
{
    char data[0x20];

    __forceinline ~MemberA_1412DE110() { Member_14006EFD0((D2BucketTable*)this); }
};
struct Base_1412DE110
{
    virtual ~Base_1412DE110() {}
};
struct Object_1412DE110 : Base_1412DE110, SecondBase_1412DE110
{
    char unk0x020[0x18];
    MemberV_1412DE110 t038;                 // 0x38
    MemberA_1412DE110 t048;                 // 0x48
    Message_141370340 t068;                 // 0x68
    char unk0x0B0[8];
    String_1412DE110 t0B8;                  // 0xB8
    Function_1412DE110 t0E0;                // 0xE0

    Object_1412DE110();
    ~Object_1412DE110() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1412DE110::Object_1412DE110() {}

// 0x00000001412DE110 thunk vdtor:Object_1412DE110
