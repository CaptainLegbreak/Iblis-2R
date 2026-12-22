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

struct Array_1402C7A70
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    Array_1402C7A70() : pData(nullptr), nCount(0), nCapacity(0) {}
    Array_1402C7A70(Array_1402C7A70&& tOther);   // 0x00000001402C8DA0
    ~Array_1402C7A70();   // 0x00000001402C46B0
};

struct Entry_1402C7A70
{
    int n00;                                // 0x00
    Array_1402C7A70 t08;                            // 0x08
};

struct Vector_1402C7A70
{
    Entry_1402C7A70* pData;                         // 0x00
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
            Entry_1402C7A70* pNew = (Entry_1402C7A70*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1402C7A70), 0x10);
            Entry_1402C7A70* pOut = pNew;
            Entry_1402C7A70* pEnd = pData + nSize;
            for (Entry_1402C7A70* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1402C7A70(static_cast<Entry_1402C7A70&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1402C7A70* p = pData; p != pEnd; ++p)
                p->~Entry_1402C7A70();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_1402C7A70& EmplaceBack();
};

// Appends an empty element and returns it.
// 0x00000001402C7A70
Entry_1402C7A70& Vector_1402C7A70::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1402C7A70* pTo = pData + nSize;
    new (pTo) Entry_1402C7A70();
    ++nSize;
    return *pTo;
}
