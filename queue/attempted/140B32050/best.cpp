// iblis: std:c++17
// Grows an allocator-backed array of 0x48-byte entries: half again at least, never below 8, moving the entries over.
#include <new>

struct IAllocator_140B32050
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// Five dwords copied as one block.
struct Block_140B32050
{
    unsigned int aValues[5];
};

// Storage through an allocator whose pointer's low bit marks storage it does not own.
struct Owned_140B30230
{
    unsigned long long nTaggedAllocator;    // 0x00
    void* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
    unsigned long long nExtra;              // 0x18

    Owned_140B30230(Owned_140B30230&& tOther);   // 0x0000000140B30230
    __forceinline ~Owned_140B30230()
    {
        if (!(nTaggedAllocator & 1))
            reinterpret_cast<IAllocator_140B32050*>(nTaggedAllocator & ~1ULL)->Free(pData);
    }
};

struct Entry_140B32050
{
    Block_140B32050 tFirst;                 // 0x00
    Block_140B32050 tSecond;                // 0x14
    Owned_140B30230 tOwned;                 // 0x28

    __forceinline Entry_140B32050(Entry_140B32050&& tOther)
        : tFirst(tOther.tFirst), tSecond(tOther.tSecond), tOwned(static_cast<Owned_140B30230&&>(tOther.tOwned))
    {
    }
};

struct Array_140B32050
{
    IAllocator_140B32050* pAllocator;       // 0x00
    Entry_140B32050* pData;                 // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    static __forceinline void MoveRange(Entry_140B32050* pTo, Entry_140B32050* pFrom, unsigned long long nCount)
    {
        if (nCount)
        {
            Entry_140B32050* const pEnd = pTo + nCount;
            new (pTo) Entry_140B32050(static_cast<Entry_140B32050&&>(*pFrom));
            for (++pTo, ++pFrom; pTo < pEnd; ++pTo, ++pFrom)
                new (pTo) Entry_140B32050(static_cast<Entry_140B32050&&>(*pFrom));
        }
    }
    static __forceinline void DestroyRange(Entry_140B32050* p, unsigned int nCount)
    {
        for (unsigned int i = 0; i < nCount; ++i)
            p[i].~Entry_140B32050();
    }
    __forceinline void Reallocate(unsigned long long nNew)
    {
        Entry_140B32050* const pNew = static_cast<Entry_140B32050*>(pAllocator->Allocate(nNew * sizeof(Entry_140B32050), 8));
        MoveRange(pNew, pData, nSize);
        DestroyRange(pData, nSize);
        pAllocator->Free(pData);
        pData = pNew;
        nCapacity = (unsigned int)nNew;
    }
    void Reserve(unsigned int nMinCapacity);
};

// 0x0000000140B32050
void Array_140B32050::Reserve(unsigned int nMinCapacity)
{
    const unsigned int nOld = nCapacity;
    if (nMinCapacity > nOld)
    {
        unsigned int nGrown = nOld + (nOld >> 1);
        unsigned int nMin = 8;
        const unsigned int& nWanted = nMinCapacity > nGrown ? nMinCapacity : nGrown;
        Reallocate(nWanted < nMin ? nMin : nWanted);
    }
}
