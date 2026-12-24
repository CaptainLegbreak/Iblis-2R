#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_14069B0B0
{
    virtual ~RefCount_14069B0B0();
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
struct WeakPtr_14069B0B0
{
    void* pObject;                          // 0x00
    RefCount_14069B0B0* pCount;                     // 0x08

    __forceinline ~WeakPtr_14069B0B0()
    {
        RefCount_14069B0B0* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_14069B0B0
{
    void* pObject;                          // 0x00
    RefCount_14069B0B0* pCount;                     // 0x08

    __forceinline void Reset()
    {
        RefCount_14069B0B0* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline ~SharedPtr_14069B0B0() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Vector_14069B0B0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_14069B0B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Owner;
void sub_0000000140676750(Owner* self);   // 0x0000000140676750
void sub_0000000140674EE0(void* pRegistry, void* pObject);   // 0x0000000140674EE0

struct Base_14069B0B0
{
    virtual ~Base_14069B0B0() {}
    char unk0x008[8];
    Vector_14069B0B0 t010;                  // 0x10
    char unk0x028[0x10];
};
struct Object_14069B0B0 : Base_14069B0B0
{
    SharedPtr_14069B0B0 tRegistry;          // 0x38

    Object_14069B0B0();
    ~Object_14069B0B0() override { 
        sub_0000000140674EE0(tRegistry.pObject, this);
        sub_0000000140676750((Owner*)this);
        tRegistry.Reset();
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14069B0B0::Object_14069B0B0() {}

// 0x000000014069B0B0 thunk vdtor:Object_14069B0B0
