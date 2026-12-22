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

// A growable array with room for N elements inside it.
template <class T, int N> struct Inline_1402C7870
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    alignas(8) char aLocal[N * sizeof(T)];  // 0x18

    Inline_1402C7870() 
    {
        nSize = 0;
        pData = (T*)aLocal;
        nCapacity = N;
        bNotOwned = 1;
    }
};
struct Triple_1402C7870 { unsigned long long an00[3]; };
struct Small_1402C7870 { int an00[3]; };

struct Entry_140087440
{
    int n00 = 0;                            // 0x00
    int n04 = 0;                            // 0x04
    int n08 = 0;                            // 0x08
    int n0C = 0;                            // 0x0C
    int n10 = 0;                            // 0x10
    int n14 = 0;                            // 0x14
    int n18 = 0;                            // 0x18
    int n1C = 0;                            // 0x1C
    int n20;                                // 0x20
    Inline_1402C7870<Triple_1402C7870, 3> t28;              // 0x28
    unsigned long long n88 = 0;             // 0x88
    Inline_1402C7870<Small_1402C7870, 3> t90;               // 0x90
    unsigned long long nD0 = 0;             // 0xD0
    unsigned long long nD8 = 0;             // 0xD8

    Entry_140087440() = default;
    Entry_140087440(Entry_140087440&& tOther);   // 0x00000001402C8A70
};
void sub_0000000140087440(Entry_140087440* pFirst, Entry_140087440* pLast);   // 0x0000000140087440

struct Vector_1402C7870
{
    Entry_140087440* pData;                         // 0x00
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
            Entry_140087440* pNew = (Entry_140087440*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140087440), 0x10);
            Entry_140087440* pOut = pNew;
            Entry_140087440* pEnd = pData + nSize;
            for (Entry_140087440* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140087440(static_cast<Entry_140087440&&>(*p));
            sub_0000000140087440(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140087440& EmplaceBack();
};

// Appends a default element and returns it.
// 0x00000001402C7870
Entry_140087440& Vector_1402C7870::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140087440* pTo = pData + nSize;
    new (pTo) Entry_140087440();
    ++nSize;
    return *pTo;
}
