// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2PathPointStrc { unsigned short X, Y; };
struct D2UnitStrc
{
    int nType;                              // 0x00
    int nClass;                             // 0x04
    int id;                                 // 0x08
};
D2PathPointStrc sub_000000014027E790(D2UnitStrc* pUnit);   // 0x000000014027E790

struct Entry_140228AF0
{
    int nUnitId;                            // 0x00
    D2PathPointStrc tPosition;              // 0x04

    Entry_140228AF0() {}
    Entry_140228AF0(int n, D2PathPointStrc t) : nUnitId(n), tPosition(t) {}
    Entry_140228AF0(const Entry_140228AF0& o) : nUnitId(o.nUnitId), tPosition(o.tPosition) {}
};

struct Vector_140228AF0
{
    Entry_140228AF0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140228AF0* pNew = (Entry_140228AF0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140228AF0), 0x10);
            Entry_140228AF0* pOut = pNew;
            Entry_140228AF0* pEnd = pData + nSize;
            for (Entry_140228AF0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140228AF0(static_cast<Entry_140228AF0&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_140228AF0& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_140228AF0* pTo = pData + nSize;
        if (nIndex < nSize)
            new (pTo) Entry_140228AF0(pData[nIndex]);
        else
            new (pTo) Entry_140228AF0(tValue);
        ++nSize;
    }
};

struct BackInserter_140228AF0
{
    Vector_140228AF0* pVector;                      // 0x00
};

// Writes the unit id (-1 for no unit) and the position of every unit in a range to a vector: std::transform with a back inserter.
// 0x0000000140228AF0
BackInserter_140228AF0* sub_0000000140228AF0(BackInserter_140228AF0* pResult, D2UnitStrc** ppFirst, D2UnitStrc** ppLast, BackInserter_140228AF0 tOut)
{
    for (; ppFirst != ppLast; ++ppFirst)
    {
        D2PathPointStrc tPosition = sub_000000014027E790(*ppFirst);
        D2UnitStrc* pUnit = *ppFirst;
        int nUnitId = -1;
        if (pUnit)
            nUnitId = pUnit->id;
        Entry_140228AF0 tEntry(nUnitId, tPosition);
        tOut.pVector->PushBack(tEntry);
    }
    *pResult = tOut;
    return pResult;
}
