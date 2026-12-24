#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141458160
{
    virtual ~RefCount_141458160();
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
struct WeakPtr_141458160
{
    void* pObject;                          // 0x00
    RefCount_141458160* pCount;                     // 0x08

    __forceinline ~WeakPtr_141458160()
    {
        RefCount_141458160* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_141458160
{
    void* pObject;                          // 0x00
    RefCount_141458160* pCount;                     // 0x08

    __forceinline void Reset()
    {
        RefCount_141458160* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline ~SharedPtr_141458160() { if (pCount) pCount->Release(); }
};

struct Object_140751D80;
void sub_0000000140751D80(Object_140751D80* pThis);   // 0x0000000140751D80

struct MemberA_141458160
{
    char data[0xA8];

    __forceinline ~MemberA_141458160() { sub_0000000140751D80((Object_140751D80*)this); }
};
struct Object_141458160
{
    char unk0x000[0x18];
    SharedPtr_141458160 t018;               // 0x18
    MemberA_141458160 t028;                 // 0x28
    SharedPtr_141458160 t0D0;               // 0xD0
    WeakPtr_141458160 t0E0;                 // 0xE0
    SharedPtr_141458160 t0F0;               // 0xF0

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_141458160(Object_141458160* pObject)
{
    delete pObject;
}

// 0x0000000141458160 thunk vdtor:Object_141458160
