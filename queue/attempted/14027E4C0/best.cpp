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

// A growable array with room for N elements inside it.
template <class T, int N> struct Inline_14027E4C0
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    alignas(8) char aLocal[N * sizeof(T)];  // 0x18

    Inline_14027E4C0() 
    {
        nSize = 0;
        pData = (T*)aLocal;
        nCapacity = N;
        bNotOwned = 1;
    }
};
struct Triple_14027E4C0 { unsigned long long an00[3]; };
struct Small_14027E4C0 { int an00[3]; };

struct Entry_140078610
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
    Inline_14027E4C0<Triple_14027E4C0, 3> t28;              // 0x28
    unsigned long long n88 = 0;             // 0x88
    Inline_14027E4C0<Small_14027E4C0, 3> t90;               // 0x90
    unsigned long long nD0 = 0;             // 0xD0
    unsigned long long nD8 = 0;             // 0xD8

    Entry_140078610() = default;
    Entry_140078610(Entry_140078610&& tOther);   // 0x000000014027F5D0
};
void sub_0000000140078610(Entry_140078610* pFirst, Entry_140078610* pLast);   // 0x0000000140078610

struct Vector_14027E4C0
{
    Entry_140078610* pData;                         // 0x00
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
            Entry_140078610* pNew = (Entry_140078610*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140078610), 0x10);
            Entry_140078610* pOut = pNew;
            Entry_140078610* pEnd = pData + nSize;
            for (Entry_140078610* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140078610(static_cast<Entry_140078610&&>(*p));
            sub_0000000140078610(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140078610& EmplaceBack();
};

// Appends a default element and returns it.
// 0x000000014027E4C0
Entry_140078610& Vector_14027E4C0::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140078610* pTo = pData + nSize;
    new (pTo) Entry_140078610();
    ++nSize;
    return *pTo;
}
