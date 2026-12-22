// 0x0000000140918530: blz::vector<Entry>::reserve: an Entry is a 64-bit key and a vector of 0x50-byte elements; the
// capacity's top bit marks storage the vector does not own. Grows by half (at least to the request), moves every
// entry into the new block, destroys and frees the old ones.
struct IAllocator_141D0CEA0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the container allocator object (its vtable pointer), whose class this unit does not know
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
static __forceinline IAllocator_141D0CEA0* Allocator_140918530() { return reinterpret_cast<IAllocator_141D0CEA0*>(&g_0000000141D0CEA0); }

struct Element_1408F5B10;
void sub_00000001408F5B10(Element_1408F5B10* pFirst, Element_1408F5B10* pLast);   // 0x00000001408F5B10

struct Element_140918530
{
    char aData[0x50];
};

struct Inner_140918530
{
    Element_140918530* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set: not owned

    void MoveFrom(Inner_140918530& tOther);   // 0x0000000140919090
    Inner_140918530(Inner_140918530&& tOther) : pData(nullptr), nSize(0), nCapacity(0) { MoveFrom(tOther); }
    Inner_140918530& operator=(Inner_140918530&& tOther)
    {
        if (this != &tOther)
        {
            Destroy();
            MoveFrom(tOther);
        }
        return *this;
    }
    __forceinline void Destroy()
    {
        sub_00000001408F5B10(reinterpret_cast<Element_1408F5B10*>(pData), reinterpret_cast<Element_1408F5B10*>(pData + nSize));
        if (nCapacity >= 0)
        {
            if (pData)
                Allocator_140918530()->Free(pData);
            pData = nullptr;
        }
    }
    ~Inner_140918530()
    {
        sub_00000001408F5B10(reinterpret_cast<Element_1408F5B10*>(pData), reinterpret_cast<Element_1408F5B10*>(pData + nSize));
        if (nCapacity >= 0)
        {
            if (pData)
                Allocator_140918530()->Free(pData);
            pData = nullptr;
        }
    }
};

struct Entry_140918530
{
    unsigned long long nKey;                // 0x00
    Inner_140918530 tValue;                 // 0x08

    Entry_140918530(Entry_140918530&& tOther) : nKey(tOther.nKey), tValue(static_cast<Inner_140918530&&>(tOther.tValue)) {}
    Entry_140918530& operator=(Entry_140918530&& tOther)
    {
        nKey = tOther.nKey;
        tValue = static_cast<Inner_140918530&&>(tOther.tValue);
        return *this;
    }
};

#include <new>

struct Range_140918530
{
    Entry_140918530* pFirst;                // 0x00
    Entry_140918530* pConstructed;          // 0x08
    Entry_140918530* pLast;                 // 0x10
};

struct Vector_140918530
{
    Entry_140918530* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: not owned

    Range_140918530 MakeGap(Entry_140918530* pPos);
};

// 0x0000000140918530
Range_140918530 Vector_140918530::MakeGap(Entry_140918530* pPos)
{
    const unsigned long long nMask = 0x7FFFFFFFFFFFFFFFull;
    const unsigned long long nCount = 1;
    unsigned long long nOld = nSize;
    Entry_140918530* pBegin = pData;
    unsigned long long nIndex = pPos - pBegin;
    unsigned long long nNew = nOld + nCount;
    nSize = nNew;
    unsigned long long nCap = nCapacity;
    if (nNew <= (nCap & nMask))
    {
        Entry_140918530* pEnd = pBegin + nOld;
        Entry_140918530* pConstructed;
        Entry_140918530* pLast;
        if (nIndex + nCount < nOld)
        {
            unsigned long long nKeep = nOld - nCount;
            Entry_140918530* pDest = pEnd;
            for (Entry_140918530* pSource = pBegin + nKeep; pSource != pEnd; ++pDest, ++pSource)
                new (pDest) Entry_140918530(static_cast<Entry_140918530&&>(*pSource));
            Entry_140918530* pFrom = pData + nKeep;
            Entry_140918530* pTo = pData + nOld;
            while (pFrom != pPos)
            {
                --pFrom;
                --pTo;
                *pTo = static_cast<Entry_140918530&&>(*pFrom);
            }
            pConstructed = pPos + nCount;
            pLast = pPos + nCount;
        }
        else
        {
            Entry_140918530* pDest = pBegin + (nIndex + nCount);
            for (Entry_140918530* pSource = pPos; pSource != pEnd; ++pDest, ++pSource)
                new (pDest) Entry_140918530(static_cast<Entry_140918530&&>(*pSource));
            pConstructed = pData + nOld;
            pLast = pData + (nIndex + nCount);
        }
        Range_140918530 tRange = { pPos, pConstructed, pLast };
        return tRange;
    }

    unsigned long long nGrow = (nCap & nMask) + ((nCap >> 1) & 0x3FFFFFFFFFFFFFFFull);
    nNew = nGrow >= nNew ? nGrow : nNew;
    nCapacity = ((nCap ^ nNew) & nMask) ^ nCap;
    unsigned long long nBytes = nNew * sizeof(Entry_140918530);
    Entry_140918530* pNew = !nBytes ? nullptr : static_cast<Entry_140918530*>(Allocator_140918530()->Alloc(nBytes, 8));
    Entry_140918530* pGap = pNew;
    for (Entry_140918530* p = pData; p != pPos; ++pGap, ++p)
        new (pGap) Entry_140918530(static_cast<Entry_140918530&&>(*p));
    Entry_140918530* pOldEnd = pData + nOld;
    Entry_140918530* pAfter = pGap + nCount;
    Entry_140918530* pDest = pAfter;
    for (Entry_140918530* p = pPos; p != pOldEnd; ++pDest, ++p)
        new (pDest) Entry_140918530(static_cast<Entry_140918530&&>(*p));
    for (Entry_140918530 *pEnd = pData + nOld, *p = pData; p != pEnd; ++p)
        p->~Entry_140918530();
    if ((long long)nCapacity >= 0 && pData)
        Allocator_140918530()->Free(pData);
    pData = pNew;
    nCapacity &= nMask;
    Range_140918530 tRange = { pGap, pGap, pAfter };
    return tRange;
}
