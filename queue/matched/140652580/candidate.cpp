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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Optional_140652580
{
    union { int nValue; };                  // 0x00
    bool bHasValue;                         // 0x04

    __forceinline Optional_140652580(const Optional_140652580& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            nValue = o.nValue;
    }
    ~Optional_140652580() { bHasValue = false; }
};
struct Entry_140652580
{
    int n00;   // 0x00
    int n04;   // 0x04
    Optional_140652580 t08;   // 0x08

    __forceinline Entry_140652580(const Entry_140652580& o) : n00(o.n00), n04(o.n04), t08(o.t08) {}
};

struct Vector_140652580
{
    Entry_140652580* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_140652580& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140652580* pNew = (Entry_140652580*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140652580), 0x10);
            Entry_140652580* pOut = pNew;
            Entry_140652580* pEnd = pData + nSize;
            for (Entry_140652580* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140652580(static_cast<Entry_140652580&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140652580* p = pData; p != pEnd; ++p)
                p->~Entry_140652580();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_140652580& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000140652580
void Vector_140652580::PushBack(const Entry_140652580& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140652580* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_140652580(static_cast<const Entry_140652580&>((*this)[nIndex]));
    else
        new (pTo) Entry_140652580(tValue);
    ++nSize;
}
