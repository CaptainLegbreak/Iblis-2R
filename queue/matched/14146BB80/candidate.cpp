#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_14146BB80
{
    virtual ~RefCount_14146BB80();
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
struct WeakPtr_14146BB80
{
    void* pObject;                          // 0x00
    RefCount_14146BB80* pCount;                     // 0x08

    __forceinline ~WeakPtr_14146BB80()
    {
        RefCount_14146BB80* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_14146BB80
{
    void* pObject;                          // 0x00
    RefCount_14146BB80* pCount;                     // 0x08

    __forceinline ~SharedPtr_14146BB80() { if (pCount) pCount->Release(); }
};

struct Base_14146BB80
{
    virtual ~Base_14146BB80() {}
};
struct Object_14146BB80 : Base_14146BB80
{
    WeakPtr_14146BB80 t008;                 // 0x08
    SharedPtr_14146BB80 t018;               // 0x18
    char unk0x028[0x10];
    SharedPtr_14146BB80 t038;               // 0x38

    Object_14146BB80();
    ~Object_14146BB80() override { sub_000000014146C1A0(); }
    void sub_000000014146C1A0();            // 0x000000014146C1A0
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14146BB80::Object_14146BB80() {}

// 0x000000014146BB80 thunk vdtor:Object_14146BB80
