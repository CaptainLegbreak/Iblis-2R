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

struct Part00_140CCC880
{
    int n00;
    int n04;

    __forceinline Part00_140CCC880(const Part00_140CCC880& o) : n00(o.n00), n04(o.n04) {}
};
struct Part08_140CCC880
{
    unsigned long long n08;
    unsigned long long n10;

    __forceinline Part08_140CCC880(const Part08_140CCC880& o) : n08(o.n08), n10(o.n10) {}
};
struct Entry_140CCC880
{
    Part00_140CCC880 t00;   // 0x00
    Part08_140CCC880 t08;   // 0x08

    __forceinline Entry_140CCC880(const Entry_140CCC880& o) : t00(o.t00), t08(o.t08) {}
};

struct Vector_140CCC880
{
    Entry_140CCC880* pData;                         // 0x00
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
            Entry_140CCC880* pNew = (Entry_140CCC880*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140CCC880), 0x10);
            Entry_140CCC880* pOut = pNew;
            Entry_140CCC880* pEnd = pData + nSize;
            for (Entry_140CCC880* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140CCC880(static_cast<Entry_140CCC880&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_140CCC880& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000140CCC880
void Vector_140CCC880::PushBack(const Entry_140CCC880& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140CCC880* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_140CCC880(static_cast<const Entry_140CCC880&>(pData[nIndex]));
    else
        new (pTo) Entry_140CCC880(tValue);
    ++nSize;
}
