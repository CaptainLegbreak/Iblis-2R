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

struct Entry_141313EB0
{
    char ab00[0x68];                        // 0x00

    Entry_141313EB0(const Entry_141313EB0& tOther);   // 0x000000014131A0A0
    ~Entry_141313EB0();   // 0x0000000141313C50
};

struct Vector_141313EB0
{
    Entry_141313EB0* pData;                         // 0x00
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
            Entry_141313EB0* pNew = (Entry_141313EB0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_141313EB0), 0x10);
            Entry_141313EB0* pOut = pNew;
            Entry_141313EB0* pEnd = pData + nSize;
            for (Entry_141313EB0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_141313EB0(static_cast<Entry_141313EB0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_141313EB0* p = pData; p != pEnd; ++p)
                p->~Entry_141313EB0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_141313EB0& EmplaceBack(const Entry_141313EB0& tValue);
};

// Appends an element and returns it.
// 0x0000000141313EB0
Entry_141313EB0& Vector_141313EB0::EmplaceBack(const Entry_141313EB0& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_141313EB0* pTo = pData + nSize;
    new (pTo) Entry_141313EB0(tValue);
    ++nSize;
    return *pTo;
}
