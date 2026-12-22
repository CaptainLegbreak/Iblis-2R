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

struct Optional_1406C1EC0
{
    union { int nValue; };                  // 0x00
    bool bHasValue;                         // 0x04

    __forceinline Optional_1406C1EC0(const Optional_1406C1EC0& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            nValue = o.nValue;
    }
    ~Optional_1406C1EC0() { bHasValue = false; }
};
struct Entry_1406C1EC0
{
    int n00;   // 0x00
    int n04;   // 0x04
    Optional_1406C1EC0 t08;   // 0x08

    __forceinline Entry_1406C1EC0(const Entry_1406C1EC0& o) : n00(o.n00), n04(o.n04), t08(o.t08) {}
};

struct Vector_1406C1EC0
{
    Entry_1406C1EC0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1406C1EC0& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1406C1EC0* pNew = (Entry_1406C1EC0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1406C1EC0), 0x10);
            Entry_1406C1EC0* pOut = pNew;
            Entry_1406C1EC0* pEnd = pData + nSize;
            for (Entry_1406C1EC0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1406C1EC0(static_cast<Entry_1406C1EC0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1406C1EC0* p = pData; p != pEnd; ++p)
                p->~Entry_1406C1EC0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1406C1EC0& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001406C1EC0
void Vector_1406C1EC0::PushBack(const Entry_1406C1EC0& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1406C1EC0* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_1406C1EC0(static_cast<const Entry_1406C1EC0&>((*this)[nIndex]));
    else
        new (pTo) Entry_1406C1EC0(tValue);
    ++nSize;
}
