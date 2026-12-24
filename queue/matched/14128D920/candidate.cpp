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

struct Entry_14128D920
{
    char ab00[0x68];                        // 0x00

    Entry_14128D920(const Entry_14128D920& tOther);   // 0x0000000141293B50
    ~Entry_14128D920();   // 0x000000014128D6C0
};

struct Vector_14128D920
{
    Entry_14128D920* pData;                         // 0x00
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
            Entry_14128D920* pNew = (Entry_14128D920*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14128D920), 0x10);
            Entry_14128D920* pOut = pNew;
            Entry_14128D920* pEnd = pData + nSize;
            for (Entry_14128D920* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14128D920(static_cast<Entry_14128D920&&>(*p));
            pEnd = pData + nSize;
            for (Entry_14128D920* p = pData; p != pEnd; ++p)
                p->~Entry_14128D920();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_14128D920& EmplaceBack(const Entry_14128D920& tValue);
};

// Appends an element and returns it.
// 0x000000014128D920
Entry_14128D920& Vector_14128D920::EmplaceBack(const Entry_14128D920& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14128D920* pTo = pData + nSize;
    new (pTo) Entry_14128D920(tValue);
    ++nSize;
    return *pTo;
}
