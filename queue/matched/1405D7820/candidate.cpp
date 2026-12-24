#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Handle_1405D7820
{
    int nId;                                // 0x00
    short nGroup;                           // 0x04
    short nVersion;                         // 0x06
};
static const Handle_1405D7820 g_0000000141576E20 = { -1, 0, -1 };   // 0x0000000141576E20
static const Handle_1405D7820 g_00000001415750E0 = { -1, 0, -1 };   // 0x00000001415750E0

// An owned handle; both constants are the invalid handle.
struct Entry_1405D7820
{
    Handle_1405D7820 tHandle;                       // 0x00

    Entry_1405D7820() : tHandle(g_00000001415750E0) {}
    Entry_1405D7820(Entry_1405D7820&& o) : tHandle(o.tHandle) { o.tHandle = g_0000000141576E20; }
    ~Entry_1405D7820() { tHandle = g_0000000141576E20; }
    Entry_1405D7820& operator=(Entry_1405D7820&& o)
    {
        tHandle = o.tHandle;
        o.tHandle = g_0000000141576E20;
        return *this;
    }
};

inline void Destroy(Entry_1405D7820* pFirst, Entry_1405D7820* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_1405D7820();
}

struct Vector_1405D7820
{
    Entry_1405D7820* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_1405D7820* Begin() { return pData; }
    Entry_1405D7820* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Entry_1405D7820* pFirst, Entry_1405D7820* pLast)
    {
        if (pFirst != pLast)
        {
            Entry_1405D7820* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = static_cast<Entry_1405D7820&&>(*pLast);
            Destroy(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: drops the elements past the new size, or grows (by half again at least).
// 0x00000001405D7820
void Vector_1405D7820::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        Erase(Begin() + nNewSize, End());
        return;
    }
    if (nNewSize <= nSize)
        return;
    if (nNewSize > nCapacity)
    {
        unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
        if (nGrown < nNewSize)
            nGrown = nNewSize;
        nCapacity = nGrown;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_1405D7820* pNew = (Entry_1405D7820*)pfnAllocate(pAllocator, nGrown * sizeof(Entry_1405D7820), 16);
        Entry_1405D7820* pDest = pNew;
        for (Entry_1405D7820 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Entry_1405D7820(static_cast<Entry_1405D7820&&>(*p));
        Destroy(pData, pData + nSize);
        if (!bNotOwned)
        {
            Entry_1405D7820* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Entry_1405D7820 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Entry_1405D7820();
    nSize = nNewSize;
}
