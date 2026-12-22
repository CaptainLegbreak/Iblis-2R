#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_140549E90
{
    virtual ~RefCount_140549E90();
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
            if (nWeaks.fetch_sub(1) == 1)
                Delete();
        }
    }

    // The same release, with the weak count tested after the subtraction as the other member's type does.
    __forceinline void ReleaseCounted()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                Delete();
        }
    }
};
struct SharedPtr_140549E90
{
    void* pObject;                          // 0x00
    RefCount_140549E90* pCount;                     // 0x08

    __forceinline ~SharedPtr_140549E90() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Owned_1407DA150;
void sub_00000001407DA150(Owned_1407DA150* pOwned);   // 0x00000001407DA150
struct Owner_140CA6880
{
    void Shutdown();   // 0x0000000140CA6880
};
extern const char g_0000000141739030[];   // 0x0000000141739030
extern const char g_0000000141717530[];   // 0x0000000141717530

struct Object_140549E90
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x48 - 0x08];
    Owned_1407DA150* pOwned;                // 0x48
    char unk0x50[0x98 - 0x50];
    void* pData;                            // 0x98
    unsigned long long nSize;               // 0xA0
    long long nCapacity;                    // 0xA8, negative when the storage is not owned
    char aInline[0x10];                     // 0xB0
    SharedPtr_140549E90 tFirst;             // 0xC0
    SharedPtr_140549E90 tSecond;            // 0xD0
};

// Destructor: releases the two shared objects and the text, deletes the owned object, then destroys the base.
// 0x0000000140549E90
void sub_0000000140549E90(Object_140549E90* pThis)
{
    if (pThis->tSecond.pCount)
        pThis->tSecond.pCount->Release();
    if (pThis->tFirst.pCount)
        pThis->tFirst.pCount->ReleaseCounted();
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pData = 0;
    }
    if (Owned_1407DA150* pOwned = pThis->pOwned)
    {
        sub_00000001407DA150(pOwned);
        GetAllocator()->Free(pOwned);
    }
    pThis->pVtbl = g_0000000141739030;
    reinterpret_cast<Owner_140CA6880*>(pThis)->Shutdown();
    pThis->pVtbl = g_0000000141717530;
}
