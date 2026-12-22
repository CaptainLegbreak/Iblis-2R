#include "D2R/Allocator.h"
#include <intrin.h>
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141341250
{
    virtual ~RefCount_141341250();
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
struct WeakPtr_141341250
{
    void* pObject;                          // 0x00
    RefCount_141341250* pCount;                     // 0x08

    __forceinline ~WeakPtr_141341250()
    {
        if (pCount && pCount->nWeaks.fetch_sub(1) - 1 == 0)
            pCount->Delete();
    }
};
struct SharedPtr_141341250
{
    void* pObject;                          // 0x00
    RefCount_141341250* pCount;                     // 0x08

    __forceinline ~SharedPtr_141341250() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141341250
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_141341250()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

void sub_000000014081FE40(void* pObject);   // 0x000000014081FE40
void sub_00000001413416E0(void* pMember);   // 0x00000001413416E0
struct Handle_141340650;
void sub_0000000141340650(Handle_141340650* pThis);   // 0x0000000141340650

struct Counted_141341250
{
    virtual ~Counted_141341250();
    char unk0x08[0x10];
    int nRefs;                              // 0x18

    __forceinline void Release()
    {
        --nRefs;
        if (nRefs <= 0)
            delete this;
    }
};
struct CountedPtr_141341250
{
    Counted_141341250* p;

    __forceinline ~CountedPtr_141341250()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
};
struct Handle_141341250
{
    void* pObject;                          // 0x00
    char unk0x08[8];

    __forceinline ~Handle_141341250() { sub_0000000141340650((Handle_141340650*)this); }
};
struct MemberA_141341250
{
    char data[0xA0];

    __forceinline ~MemberA_141341250() { sub_00000001413416E0((void*)this); }
};
struct SecondBase_141341250
{
    Handle_141341250 tHandle;               // 0x10

    virtual ~SecondBase_141341250() {}
};
struct __declspec(novtable) FirstBase_141341250
{
    virtual ~FirstBase_141341250() {}
};
struct Object_141341250 : FirstBase_141341250, SecondBase_141341250
{
    char unk0x020[8];
    WeakPtr_141341250 t028;                 // 0x28
    char unk0x038[8];
    String_141341250 t040;                  // 0x40
    char unk0x068[8];
    MemberA_141341250 t070;                 // 0x70
    CountedPtr_141341250 t110;              // 0x110
    char unk0x118[8];
    bool bRegistered;                       // 0x120

    Object_141341250();
    virtual ~Object_141341250() { Unregister(); }
    __forceinline void Unregister()
    {
        // non-original: keeps the load below the vtable stores, as the image has it
        _ReadWriteBarrier();
        void* pObject = tHandle.pObject;
        if (pObject && bRegistered)
            sub_000000014081FE40(pObject);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141341250::Object_141341250() {}

// 0x0000000141341250 thunk vdtor:Object_141341250
