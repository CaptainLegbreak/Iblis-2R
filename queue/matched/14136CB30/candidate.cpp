#include "D2R/Allocator.h"
#include <intrin.h>

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_14136CB30
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_14136CB30()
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
struct Function_14136CB30
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_14136CB30()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};
struct Host_14136CB30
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
struct SecondBase_14136CB30
{
    int nId;                                // 0x08
    Host_14136CB30* pHost;                  // 0x10

    virtual ~SecondBase_14136CB30() { (*(Host_14136CB30* volatile*)&pHost)->Remove(*(int volatile*)&nId); } 
};
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0
struct MemberV_14136CB30
{
    // non-original: written and read as volatile so that the next base's member loads stay below this store
    const void* volatile pVtbl;
    void* p;

    __forceinline ~MemberV_14136CB30() { pVtbl = g_000000014175CFD0; }
};

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

struct Message_1413FF140
{
    char data[0x48];

    ~Message_1413FF140();                   // 0x00000001413FF140
};
struct MemberA_14136CB30
{
    char data[0x20];

    __forceinline ~MemberA_14136CB30() { Member_140079D20((D2BucketTable*)this); }
};
struct Base_14136CB30
{
    virtual ~Base_14136CB30() {}
};
struct Object_14136CB30 : Base_14136CB30, SecondBase_14136CB30
{
    char unk0x020[0x18];
    MemberV_14136CB30 t038;                 // 0x38
    MemberA_14136CB30 t048;                 // 0x48
    Message_1413FF140 t068;                 // 0x68
    String_14136CB30 t0B0;                  // 0xB0
    Function_14136CB30 t0D8;                // 0xD8

    Object_14136CB30();
    ~Object_14136CB30() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14136CB30::Object_14136CB30() {}

// 0x000000014136CB30 thunk vdtor:Object_14136CB30
