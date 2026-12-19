typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Allocator_1410F4660;
struct AllocatorVtbl_1410F4660
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_1410F4660* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_1410F4660* pThis, void* pMemory);   // 0x20
};
struct Allocator_1410F4660
{
    AllocatorVtbl_1410F4660* pVtbl;
};
Allocator_1410F4660* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

extern void* g_00000001417D2E00[];   // 0x00000001417D2E00

struct UnknownFieldSet_1410F4660
{
    void* pFields;
    UnknownFieldSet_1410F4660() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x28 bytes, held by value in the vector below.
struct Message_1410F4660
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1410F4660 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* n18;
    void* n20;

    Message_1410F4660()
        : pVtbl(g_00000001417D2E00)
    {
        SharedCtor();
    }
    Message_1410F4660(const Message_1410F4660& from)
        : pVtbl(g_00000001417D2E00)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
        n20 = 0;
    }
    void MergeFrom(const Message_1410F4660& from);   // 0x00000001411C5AE0

    // The scalar deleting destructor in vtable slot 0, called with no delete flag.
    void Destroy()
    {
        typedef void* (*DeletingDtor)(Message_1410F4660* pThis, unsigned int nFlags);
        (*(DeletingDtor const*)pVtbl)(this, 0);
    }
};

__forceinline void UninitializedCopy_1410F4660(const Message_1410F4660* pFirst, const Message_1410F4660* pLast, Message_1410F4660* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Message_1410F4660(*pFirst);
}

__forceinline void DestroyRange_1410F4660(Message_1410F4660* pFirst, Message_1410F4660* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->Destroy();
}

struct Vector_1410F4660
{
    Message_1410F4660* pData;               // 0x00
    size_t nCount;                          // 0x08
    size_t nCapacity : 63;                  // 0x10
    size_t bNotOwned : 1;                   //       the storage belongs to someone else

    __forceinline void Grow(size_t nNeeded)
    {
        size_t nGrowth = nCapacity + nCapacity / 2 >= nNeeded ? nCapacity / 2 : nNeeded - nCapacity;
        size_t nNew = nCapacity + nGrowth;
        nCapacity = nNew;
        Allocator_1410F4660* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(Allocator_1410F4660*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
        Message_1410F4660* pNew = (Message_1410F4660*)pfnAlloc(pAllocator, nNew * sizeof(Message_1410F4660), 0x10);
        UninitializedCopy_1410F4660(pData, pData + nCount, pNew);
        DestroyRange_1410F4660(pData, pData + nCount);
        Message_1410F4660* pOld = pData;
        if (!bNotOwned)
        {
            Allocator_1410F4660* pFreeFrom = sub_0000000140BB4BD0();
            pFreeFrom->pVtbl->pfnFree(pFreeFrom, pOld);
        }
        bNotOwned = 0;
        pData = pNew;
    }
};

// Appends a default-constructed message, growing the storage by half when it is full.
// 0x00000001410F4660
void sub_00000001410F4660(Vector_1410F4660* pVector)
{
    if (pVector->nCount == pVector->nCapacity)
    {
        size_t nNeeded = pVector->nCapacity + 1;
        if (nNeeded > pVector->nCapacity)
            pVector->Grow(nNeeded);
    }
    new (&pVector->pData[pVector->nCount]) Message_1410F4660();
    ++pVector->nCount;
}
