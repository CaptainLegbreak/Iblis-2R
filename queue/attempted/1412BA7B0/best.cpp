#include "D2R/Allocator.h"
#include <intrin.h>
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1412BA7B0
{
    virtual ~RefCount_1412BA7B0();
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
struct WeakPtr_1412BA7B0
{
    void* pObject;                          // 0x00
    RefCount_1412BA7B0* pCount;                     // 0x08

    __forceinline ~WeakPtr_1412BA7B0()
    {
        if (pCount && pCount->nWeaks.fetch_sub(1) - 1 == 0)
            pCount->Delete();
    }
};
struct SharedPtr_1412BA7B0
{
    void* pObject;                          // 0x00
    RefCount_1412BA7B0* pCount;                     // 0x08

    __forceinline ~SharedPtr_1412BA7B0() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1412BA7B0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1412BA7B0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

void sub_00000001407AED20(void* pObject);   // 0x00000001407AED20
void sub_00000001412BAC40(void* pMember);   // 0x00000001412BAC40
struct Handle_1412B9BB0;
void sub_00000001412B9BB0(Handle_1412B9BB0* pThis);   // 0x00000001412B9BB0

struct Counted_1412BA7B0
{
    virtual ~Counted_1412BA7B0();
    char unk0x08[0x10];
    int nRefs;                              // 0x18

    __forceinline void Release()
    {
        --nRefs;
        if (nRefs <= 0)
            delete this;
    }
};
struct CountedPtr_1412BA7B0
{
    Counted_1412BA7B0* p;

    __forceinline ~CountedPtr_1412BA7B0()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
};
struct Handle_1412BA7B0
{
    void* pObject;                          // 0x00
    char unk0x08[8];

    __forceinline ~Handle_1412BA7B0() { sub_00000001412B9BB0((Handle_1412B9BB0*)this); }
};
struct MemberA_1412BA7B0
{
    char data[0xA0];

    __forceinline ~MemberA_1412BA7B0() { sub_00000001412BAC40((void*)this); }
};
struct SecondBase_1412BA7B0
{
    Handle_1412BA7B0 tHandle;               // 0x10

    virtual ~SecondBase_1412BA7B0() {}
};
struct __declspec(novtable) FirstBase_1412BA7B0
{
    virtual ~FirstBase_1412BA7B0() {}
};
struct Object_1412BA7B0 : FirstBase_1412BA7B0, SecondBase_1412BA7B0
{
    char unk0x020[8];
    WeakPtr_1412BA7B0 t028;                 // 0x28
    char unk0x038[8];
    String_1412BA7B0 t040;                  // 0x40
    char unk0x068[8];
    MemberA_1412BA7B0 t070;                 // 0x70
    CountedPtr_1412BA7B0 t110;              // 0x110
    char unk0x118[8];
    bool bRegistered;                       // 0x120

    Object_1412BA7B0();
    virtual ~Object_1412BA7B0() { Unregister(); }
    __forceinline void Unregister()
    {
        // non-original: keeps the load below the vtable stores, as the image has it
        _ReadWriteBarrier();
        void* pObject = tHandle.pObject;
        if (pObject && bRegistered)
            sub_00000001407AED20(pObject);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1412BA7B0::Object_1412BA7B0() {}

// 0x00000001412BA7B0 thunk vdtor:Object_1412BA7B0
