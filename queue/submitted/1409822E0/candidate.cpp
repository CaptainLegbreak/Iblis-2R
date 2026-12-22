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

void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0

// An owning pointer: moving it leaves null behind.
struct Entry_1409822E0
{
    void* pObject;                     // 0x00

    Entry_1409822E0(Entry_1409822E0&& t) : pObject(t.pObject) { t.pObject = nullptr; }
    Entry_1409822E0& operator=(Entry_1409822E0&& t)
    {
        if (pObject)
            sub_000000014084CCB0(pObject);
        pObject = t.pObject;
        t.pObject = nullptr;
        return *this;
    }
    ~Entry_1409822E0()
    {
        if (pObject)
            sub_000000014084CCB0(pObject);
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409822E0
{
    Entry_1409822E0* pFirst;                        // 0x00
    Entry_1409822E0* pAssign;                       // 0x08
    Entry_1409822E0* pLast;                         // 0x10
};

struct Vector_1409822E0
{
    Entry_1409822E0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes)
    {
        return !nBytes ? nullptr : reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Allocate(nBytes, 8);
    }
    static __forceinline Entry_1409822E0* CopyRange(Entry_1409822E0* p, Entry_1409822E0* pEnd, Entry_1409822E0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1409822E0(static_cast<Entry_1409822E0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Entry_1409822E0* pFirst, Entry_1409822E0* pLast, Entry_1409822E0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Entry_1409822E0&&>(*--pLast);
    }
    Gap_1409822E0 InsertGap(Entry_1409822E0* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x00000001409822E0
Gap_1409822E0 Vector_1409822E0::InsertGap(Entry_1409822E0* pPosition, unsigned long long n)
{
    Gap_1409822E0 tGap;
    unsigned long long nOldSize = nSize;
    unsigned long long nIndex = pPosition - pData;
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
            CopyRange(pPosition, pData + nOldSize, pData + (nIndex + n));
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
        Entry_1409822E0* pNew = (Entry_1409822E0*)Allocate(nNew * sizeof(Entry_1409822E0));
        Entry_1409822E0* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1409822E0* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        for (Entry_1409822E0 *p = pData, *pEnd = pData + nOldSize; p != pEnd; ++p)
            p->~Entry_1409822E0();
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
