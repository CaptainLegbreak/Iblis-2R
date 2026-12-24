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

struct Array_14027E660
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    Array_14027E660() : pData(nullptr), nCount(0), nCapacity(0) {}
    Array_14027E660(Array_14027E660&& tOther);   // 0x000000014027F8C0
    ~Array_14027E660();   // 0x000000014027B5C0
};

struct Entry_14027E660
{
    int n00;                                // 0x00
    Array_14027E660 t08;                            // 0x08
};

struct Vector_14027E660
{
    Entry_14027E660* pData;                         // 0x00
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
            Entry_14027E660* pNew = (Entry_14027E660*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14027E660), 0x10);
            Entry_14027E660* pOut = pNew;
            Entry_14027E660* pEnd = pData + nSize;
            for (Entry_14027E660* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14027E660(static_cast<Entry_14027E660&&>(*p));
            pEnd = pData + nSize;
            for (Entry_14027E660* p = pData; p != pEnd; ++p)
                p->~Entry_14027E660();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_14027E660& EmplaceBack();
};

// Appends an empty element and returns it.
// 0x000000014027E660
Entry_14027E660& Vector_14027E660::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14027E660* pTo = pData + nSize;
    new (pTo) Entry_14027E660();
    ++nSize;
    return *pTo;
}
