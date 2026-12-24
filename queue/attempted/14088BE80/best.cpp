// iblis: std:c++17
#include <atomic>
#include <new>
#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_14088BE80
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_14088BE80() : bNotOwned(0), nCapacity(0), pData(nullptr), nSize(0) {}
    Array_14088BE80(Array_14088BE80&& tOther) : Array_14088BE80() { *this = static_cast<Array_14088BE80&&>(tOther); }
    Array_14088BE80& operator=(Array_14088BE80&& tOther);   // 0x0000000140207610
};

struct Entry_14088BE80
{
    int n00;                                // 0x00
    Array_14088BE80 t08;                            // 0x08

    Entry_14088BE80(Entry_14088BE80&& o) : n00(o.n00), t08(static_cast<Array_14088BE80&&>(o.t08)) {}
};
void sub_0000000140843D40(Entry_14088BE80* pFirst, Entry_14088BE80* pLast);   // 0x0000000140843D40

struct Vector_14088BE80
{
    Entry_14088BE80* pData;                         // 0x00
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
            Entry_14088BE80* pNew = (Entry_14088BE80*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14088BE80), 0x10);
            Entry_14088BE80* pOut = pNew;
            Entry_14088BE80* pEnd = pData + nSize;
            for (Entry_14088BE80* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14088BE80(static_cast<Entry_14088BE80&&>(*p));
            sub_0000000140843D40(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_14088BE80& EmplaceBack(Entry_14088BE80&& tValue);
};

// Appends an element and returns it.
// 0x000000014088BE80
Entry_14088BE80& Vector_14088BE80::EmplaceBack(Entry_14088BE80&& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14088BE80* pTo = new (pData + nSize) Entry_14088BE80(static_cast<Entry_14088BE80&&>(tValue));
    ++nSize;
    return *pTo;
}
