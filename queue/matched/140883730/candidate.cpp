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

struct Half_140883730
{
    unsigned long long an00[0x30 / 8];      // 0x00

    Half_140883730(const Half_140883730& tOther);   // 0x0000000140876550
};

struct Entry_140882530
{
    Half_140883730 tFirst;                          // 0x00
    Half_140883730 tSecond;                         // 0x30

    Entry_140882530(const Entry_140882530& o) : tFirst(o.tFirst), tSecond(o.tSecond) {}
};
void sub_0000000140882530(Entry_140882530* pFirst, Entry_140882530* pLast);   // 0x0000000140882530

struct Vector_140883730
{
    Entry_140882530* pData;                         // 0x00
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
            Entry_140882530* pNew = (Entry_140882530*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140882530), 0x10);
            Entry_140882530* pOut = pNew;
            Entry_140882530* pEnd = pData + nSize;
            for (Entry_140882530* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140882530(static_cast<Entry_140882530&&>(*p));
            sub_0000000140882530(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_140882530& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000140883730
void Vector_140883730::PushBack(const Entry_140882530& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140882530* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_140882530(static_cast<const Entry_140882530&>(pData[nIndex]));
    else
        new (pTo) Entry_140882530(tValue);
    ++nSize;
}
