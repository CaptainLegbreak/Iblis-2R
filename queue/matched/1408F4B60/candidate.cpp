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

struct Half_1408F4B60
{
    unsigned long long an00[0x30 / 8];      // 0x00

    Half_1408F4B60(const Half_1408F4B60& tOther);   // 0x00000001408E7980
};

struct Entry_1408F3960
{
    Half_1408F4B60 tFirst;                          // 0x00
    Half_1408F4B60 tSecond;                         // 0x30

    Entry_1408F3960(const Entry_1408F3960& o) : tFirst(o.tFirst), tSecond(o.tSecond) {}
};
void sub_00000001408F3960(Entry_1408F3960* pFirst, Entry_1408F3960* pLast);   // 0x00000001408F3960

struct Vector_1408F4B60
{
    Entry_1408F3960* pData;                         // 0x00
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
            Entry_1408F3960* pNew = (Entry_1408F3960*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1408F3960), 0x10);
            Entry_1408F3960* pOut = pNew;
            Entry_1408F3960* pEnd = pData + nSize;
            for (Entry_1408F3960* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1408F3960(static_cast<Entry_1408F3960&&>(*p));
            sub_00000001408F3960(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1408F3960& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001408F4B60
void Vector_1408F4B60::PushBack(const Entry_1408F3960& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1408F3960* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_1408F3960(static_cast<const Entry_1408F3960&>(pData[nIndex]));
    else
        new (pTo) Entry_1408F3960(tValue);
    ++nSize;
}
