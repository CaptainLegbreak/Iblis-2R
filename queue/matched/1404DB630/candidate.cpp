#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1404DB630
{
    virtual ~RefCount_1404DB630();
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
struct SharedPtr_1404DB630
{
    void* pObject;                          // 0x00
    RefCount_1404DB630* pCount;                     // 0x08

    __forceinline ~SharedPtr_1404DB630() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Owned_140769030;
void sub_0000000140769030(Owned_140769030* pOwned);   // 0x0000000140769030
struct Owner_140C2AD70
{
    void Shutdown();   // 0x0000000140C2AD70
};
extern const char g_000000014164C458[];   // 0x000000014164C458
extern const char g_000000014162B7E0[];   // 0x000000014162B7E0

struct Object_1404DB630
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x48 - 0x08];
    Owned_140769030* pOwned;                // 0x48
    char unk0x50[0x98 - 0x50];
    void* pData;                            // 0x98
    unsigned long long nSize;               // 0xA0
    long long nCapacity;                    // 0xA8, negative when the storage is not owned
    char aInline[0x10];                     // 0xB0
    SharedPtr_1404DB630 tFirst;             // 0xC0
    SharedPtr_1404DB630 tSecond;            // 0xD0
};

// Destructor: releases the two shared objects and the text, deletes the owned object, then destroys the base.
// 0x00000001404DB630
void sub_00000001404DB630(Object_1404DB630* pThis)
{
    if (pThis->tSecond.pCount)
        pThis->tSecond.pCount->Release();
    if (pThis->tFirst.pCount)
        pThis->tFirst.pCount->ReleaseCounted();
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pData = 0;
    }
    if (Owned_140769030* pOwned = pThis->pOwned)
    {
        sub_0000000140769030(pOwned);
        GetAllocator()->Free(pOwned);
    }
    pThis->pVtbl = g_000000014164C458;
    reinterpret_cast<Owner_140C2AD70*>(pThis)->Shutdown();
    pThis->pVtbl = g_000000014162B7E0;
}
