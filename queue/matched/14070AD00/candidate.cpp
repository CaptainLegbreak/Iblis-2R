#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_14070AD00
{
    virtual ~RefCount_14070AD00();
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
struct WeakPtr_14070AD00
{
    void* pObject;                          // 0x00
    RefCount_14070AD00* pCount;                     // 0x08

    __forceinline ~WeakPtr_14070AD00()
    {
        RefCount_14070AD00* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_14070AD00
{
    void* pObject;                          // 0x00
    RefCount_14070AD00* pCount;                     // 0x08

    __forceinline void Reset()
    {
        RefCount_14070AD00* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline ~SharedPtr_14070AD00() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Vector_14070AD00
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_14070AD00()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Owner;
void sub_00000001406E6380(Owner* self);   // 0x00000001406E6380
void sub_00000001406E4B10(void* pRegistry, void* pObject);   // 0x00000001406E4B10

struct Base_14070AD00
{
    virtual ~Base_14070AD00() {}
    char unk0x008[8];
    Vector_14070AD00 t010;                  // 0x10
    char unk0x028[0x10];
};
struct Object_14070AD00 : Base_14070AD00
{
    SharedPtr_14070AD00 tRegistry;          // 0x38

    Object_14070AD00();
    ~Object_14070AD00() override { 
        sub_00000001406E4B10(tRegistry.pObject, this);
        sub_00000001406E6380((Owner*)this);
        tRegistry.Reset();
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14070AD00::Object_14070AD00() {}

// 0x000000014070AD00 thunk vdtor:Object_14070AD00
