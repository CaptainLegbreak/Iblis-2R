#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1414E6790
{
    virtual ~RefCount_1414E6790();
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
struct WeakPtr_1414E6790
{
    void* pObject;                          // 0x00
    RefCount_1414E6790* pCount;                     // 0x08

    __forceinline ~WeakPtr_1414E6790()
    {
        RefCount_1414E6790* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_1414E6790
{
    void* pObject;                          // 0x00
    RefCount_1414E6790* pCount;                     // 0x08

    __forceinline void Reset()
    {
        RefCount_1414E6790* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline ~SharedPtr_1414E6790() { if (pCount) pCount->Release(); }
};

struct Object_1407C28C0;
void sub_00000001407C28C0(Object_1407C28C0* pThis);   // 0x00000001407C28C0

struct MemberA_1414E6790
{
    char data[0xA8];

    __forceinline ~MemberA_1414E6790() { sub_00000001407C28C0((Object_1407C28C0*)this); }
};
struct Object_1414E6790
{
    char unk0x000[0x18];
    SharedPtr_1414E6790 t018;               // 0x18
    MemberA_1414E6790 t028;                 // 0x28
    SharedPtr_1414E6790 t0D0;               // 0xD0
    WeakPtr_1414E6790 t0E0;                 // 0xE0
    SharedPtr_1414E6790 t0F0;               // 0xF0

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_1414E6790(Object_1414E6790* pObject)
{
    delete pObject;
}

// 0x00000001414E6790 thunk vdtor:Object_1414E6790
