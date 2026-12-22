#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1414FA1B0
{
    virtual ~RefCount_1414FA1B0();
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
struct WeakPtr_1414FA1B0
{
    void* pObject;                          // 0x00
    RefCount_1414FA1B0* pCount;                     // 0x08

    __forceinline ~WeakPtr_1414FA1B0()
    {
        RefCount_1414FA1B0* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_1414FA1B0
{
    void* pObject;                          // 0x00
    RefCount_1414FA1B0* pCount;                     // 0x08

    __forceinline ~SharedPtr_1414FA1B0() { if (pCount) pCount->Release(); }
};

struct Base_1414FA1B0
{
    virtual ~Base_1414FA1B0() {}
};
struct Object_1414FA1B0 : Base_1414FA1B0
{
    WeakPtr_1414FA1B0 t008;                 // 0x08
    SharedPtr_1414FA1B0 t018;               // 0x18
    char unk0x028[0x10];
    SharedPtr_1414FA1B0 t038;               // 0x38

    Object_1414FA1B0();
    ~Object_1414FA1B0() override { sub_00000001414FA7D0(); }
    void sub_00000001414FA7D0();            // 0x00000001414FA7D0
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1414FA1B0::Object_1414FA1B0() {}

// 0x00000001414FA1B0 thunk vdtor:Object_1414FA1B0
