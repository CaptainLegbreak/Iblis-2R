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

struct Entry_14030CE50
{
    unsigned char b00;                      // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10

    Entry_14030CE50(const unsigned long long& a, const unsigned long long& b, const unsigned char& c) : b00(c), n08(b), n10(a) {}
    Entry_14030CE50(Entry_14030CE50&& o)
    {
        n10 = o.n10;
        n08 = o.n08;
        b00 = o.b00;
    }
};

struct Vector_14030CE50
{
    Entry_14030CE50* pData;                         // 0x00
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
            Entry_14030CE50* pNew = (Entry_14030CE50*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14030CE50), 0x10);
            Entry_14030CE50* pOut = pNew;
            Entry_14030CE50* pEnd = pData + nSize;
            for (Entry_14030CE50* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14030CE50(static_cast<Entry_14030CE50&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_14030CE50& EmplaceBack(const unsigned long long& nA, const unsigned long long& nB, const unsigned char& nC);
};

// Appends an element and returns it.
// 0x000000014030CE50
Entry_14030CE50& Vector_14030CE50::EmplaceBack(const unsigned long long& nA, const unsigned long long& nB, const unsigned char& nC)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14030CE50* pTo = pData + nSize;
    new (pTo) Entry_14030CE50(nA, nB, nC);
    ++nSize;
    return *pTo;
}
