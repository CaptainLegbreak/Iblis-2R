#include "D2R/Allocator.h"
#include <intrin.h>

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Vector_14136F120
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_14136F120()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Registry_141361150;
void sub_0000000141361150(Registry_141361150* pThis, unsigned long long nKey);   // 0x0000000141361150
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710

struct MemberA_14136F120
{
    char data[0x20];

    __forceinline ~MemberA_14136F120() { Member_140079D20((D2BucketTable*)this); }
};
struct MemberB_14136F120
{
    char data[0x20];

    __forceinline ~MemberB_14136F120() { sub_0000000140545710((Map_140545710*)this); }
};

struct Host_14136F120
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
struct SecondBase_14136F120
{
    int nId;                                // 0x08
    Host_14136F120* pHost;                  // 0x10

    __forceinline void Unregister() { pHost->Remove(nId); }
    virtual ~SecondBase_14136F120() { (*(Host_14136F120* volatile*)&pHost)->Remove(*(int volatile*)&nId); }
};
struct __declspec(novtable) ThirdBase_14136F120
{
    virtual ~ThirdBase_14136F120() {}
};
extern const char g_000000014178C008[];   // 0x000000014178C008
struct Member30_14136F120
{
    // non-original: written and read as volatile so that the next base's member loads stay below this store
    const void* volatile pVtbl;
    void* p;

    __forceinline ~Member30_14136F120() { pVtbl = g_000000014178C008; }
};

struct Base_14136F120
{
    virtual ~Base_14136F120() {}
};
struct Object_14136F120 : Base_14136F120, SecondBase_14136F120, ThirdBase_14136F120
{
    char unk0x028[8];
    Member30_14136F120 t030;                // 0x30
    MemberA_14136F120 t040;                 // 0x40
    Registry_141361150* pRegistry;          // 0x60
    char unk0x068[8];
    Vector_14136F120 t070;                  // 0x70
    MemberB_14136F120 t088;                 // 0x88
    MemberA_14136F120 t0A8;                 // 0xA8

    Object_14136F120();
    ~Object_14136F120() override { sub_0000000141361150(pRegistry, (unsigned long long)static_cast<ThirdBase_14136F120*>(this)); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14136F120::Object_14136F120() {}

// 0x000000014136F120 thunk vdtor:Object_14136F120
