// iblis: std:c++17
// Grows an allocator-backed array of 0x48-byte entries: half again at least, never below 8, moving the entries over.
#include <new>

struct IAllocator_140AB8090
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// Five dwords copied as one block.
struct Block_140AB8090
{
    unsigned int aValues[5];
};

// Storage through an allocator whose pointer's low bit marks storage it does not own.
struct Owned_140AB6270
{
    unsigned long long nTaggedAllocator;    // 0x00
    void* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
    unsigned long long nExtra;              // 0x18

    Owned_140AB6270(Owned_140AB6270&& tOther);   // 0x0000000140AB6270
    __forceinline ~Owned_140AB6270()
    {
        if (!(nTaggedAllocator & 1))
            reinterpret_cast<IAllocator_140AB8090*>(nTaggedAllocator & ~1ULL)->Free(pData);
    }
};

struct Entry_140AB8090
{
    Block_140AB8090 tFirst;                 // 0x00
    Block_140AB8090 tSecond;                // 0x14
    Owned_140AB6270 tOwned;                 // 0x28

    __forceinline Entry_140AB8090(Entry_140AB8090&& tOther)
        : tFirst(tOther.tFirst), tSecond(tOther.tSecond), tOwned(static_cast<Owned_140AB6270&&>(tOther.tOwned))
    {
    }
};

struct Array_140AB8090
{
    IAllocator_140AB8090* pAllocator;       // 0x00
    Entry_140AB8090* pData;                 // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    static __forceinline void MoveRange(Entry_140AB8090* pTo, Entry_140AB8090* pFrom, unsigned long long nCount)
    {
        if (nCount)
        {
            Entry_140AB8090* const pEnd = pTo + nCount;
            new (pTo) Entry_140AB8090(static_cast<Entry_140AB8090&&>(*pFrom));
            for (++pTo, ++pFrom; pTo < pEnd; ++pTo, ++pFrom)
                new (pTo) Entry_140AB8090(static_cast<Entry_140AB8090&&>(*pFrom));
        }
    }
    static __forceinline void DestroyRange(Entry_140AB8090* p, unsigned int nCount)
    {
        for (unsigned int i = 0; i < nCount; ++i)
            p[i].~Entry_140AB8090();
    }
    __forceinline void Reallocate(unsigned long long nNew)
    {
        Entry_140AB8090* const pNew = static_cast<Entry_140AB8090*>(pAllocator->Allocate(nNew * sizeof(Entry_140AB8090), 8));
        MoveRange(pNew, pData, nSize);
        DestroyRange(pData, nSize);
        pAllocator->Free(pData);
        pData = pNew;
        nCapacity = (unsigned int)nNew;
    }
    void Reserve(unsigned int nMinCapacity);
};

// 0x0000000140AB8090
void Array_140AB8090::Reserve(unsigned int nMinCapacity)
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
