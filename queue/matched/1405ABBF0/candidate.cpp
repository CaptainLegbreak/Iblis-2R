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

struct Part_1405ABBF0
{
    unsigned long long an00[3];             // 0x00

    Part_1405ABBF0(const Part_1405ABBF0& tOther);   // 0x00000001405AE2B0
};
Part_1405ABBF0* Array_1405AE1B0(Part_1405ABBF0* pTo, Part_1405ABBF0* pFrom);   // 0x00000001405AE1B0

struct Entry_1405AD880
{
    struct Key { unsigned long long a; unsigned long long b; Key(const Key& o) : a(o.a), b(o.b) {} } t00;   // 0x00
    union { Part_1405ABBF0 t10; };                  // 0x10
    union { Part_1405ABBF0 t28; };                  // 0x28

    __forceinline Entry_1405AD880(Entry_1405AD880&& o) : t00(o.t00)
    {
        Array_1405AE1B0(&t10, &o.t10);
        Array_1405AE1B0(&t28, &o.t28);
    }
    __forceinline Entry_1405AD880(const Entry_1405AD880& o) : t00(o.t00), t10(o.t10), t28(o.t28) {}
};
void sub_00000001405AD880(Entry_1405AD880* pFirst, Entry_1405AD880* pLast);   // 0x00000001405AD880

struct Vector_1405ABBF0
{
    Entry_1405AD880* pData;                         // 0x00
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
            Entry_1405AD880* pNew = (Entry_1405AD880*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1405AD880), 0x10);
            Entry_1405AD880* pOut = pNew;
            Entry_1405AD880* pEnd = pData + nSize;
            for (Entry_1405AD880* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1405AD880(static_cast<Entry_1405AD880&&>(*p));
            sub_00000001405AD880(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1405AD880& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001405ABBF0
void Vector_1405ABBF0::PushBack(const Entry_1405AD880& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1405AD880* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_1405AD880(static_cast<const Entry_1405AD880&>(pData[nIndex]));
    else
        new (pTo) Entry_1405AD880(tValue);
    ++nSize;
}
