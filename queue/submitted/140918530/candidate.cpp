// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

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
                reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Free(pData);
            pData = nullptr;
        }
    }
    ~Inner_140918530()
    {
        sub_00000001408F5B10(reinterpret_cast<Element_1408F5B10*>(pData), reinterpret_cast<Element_1408F5B10*>(pData + nSize));
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct Entry_140918530
{
    unsigned long long nKey;                // 0x00
    Inner_140918530 tValue;                 // 0x08

    Entry_140918530(Entry_140918530&& tOther) : tValue(static_cast<Inner_140918530&&>(tOther.tValue)), nKey(tOther.nKey) {} 
    Entry_140918530& operator=(Entry_140918530&& tOther)
    {
        nKey = tOther.nKey;
        tValue = static_cast<Inner_140918530&&>(tOther.tValue);
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140918530
{
    Entry_140918530* pFirst;                        // 0x00
    Entry_140918530* pAssign;                       // 0x08
    Entry_140918530* pLast;                         // 0x10
};

struct Vector_140918530
{
    Entry_140918530* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes)
    {
        return !nBytes ? nullptr : reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Allocate(nBytes, 8);
    }
    static __forceinline Entry_140918530* CopyRange(Entry_140918530* p, Entry_140918530* pEnd, Entry_140918530* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
        {
            Entry_140918530& tFrom = *p;
            new (pTo) Entry_140918530(static_cast<Entry_140918530&&>(tFrom));
        }
        return pTo;
    }
    // The same with the range by reference, as the move past the end takes it.
    static __forceinline Entry_140918530* CopyTail(Entry_140918530* const& pFirst, Entry_140918530* const& pEnd, Entry_140918530* const& pInto)
    {
        Entry_140918530* pTo = pInto;
        for (Entry_140918530* p = pFirst; p != pEnd; ++pTo, ++p)
        {
            Entry_140918530& tFrom = *p;
            new (pTo) Entry_140918530(static_cast<Entry_140918530&&>(tFrom));
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Entry_140918530* pFirst, Entry_140918530* pLast, Entry_140918530* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Entry_140918530&&>(*--pLast);
    }
    Gap_140918530 InsertGap(Entry_140918530* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x0000000140918530
Gap_140918530 Vector_140918530::InsertGap(Entry_140918530* pPosition, unsigned long long n)
{
    n = 1;                                          // every caller passes 1: LTCG made the count a constant
    Gap_140918530 tGap;
    unsigned long long nIndex = pPosition - pData;
    unsigned long long nOldSize = nSize;
    nSize += n;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        
        if (nIndex + n < nOldSize)
        {
            CopyRange(pData + (nOldSize - n), pData + nOldSize, pData + nOldSize);
            MoveBackward(pPosition, pData + (nOldSize - n), pData + nOldSize);
            tGap.pFirst = pPosition;
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            CopyTail(pPosition, pData + nOldSize, pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = pData + nOldSize;
            tGap.pLast = pData + (nIndex + n);
        }
    }
    else
    {
        unsigned long long nGrown = nCapacity + (nCapacity >> 1);
        const unsigned long long& nMax = nGrown >= nNew ? nGrown : nNew;
        nNew = nMax;
        nCapacity = nNew;
        Entry_140918530* pNew = (Entry_140918530*)Allocate(nNew * sizeof(Entry_140918530));
        Entry_140918530* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_140918530* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        for (Entry_140918530 *p = pData, *pEnd = pData + nOldSize; p != pEnd; ++p)
            p->~Entry_140918530();
        if (!bNotOwned && pData)
            reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
