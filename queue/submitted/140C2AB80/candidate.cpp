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

struct Array_140C2AB80
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    ~Array_140C2AB80();   // 0x0000000140C2ACC0
};

struct Entry_140C2AB80
{
    unsigned long long n00;                 // 0x00
    Array_140C2AB80 t08;                            // 0x08

    Entry_140C2AB80(Entry_140C2AB80&& tOther);   // 0x0000000140C2AED0
};

struct Vector_140C2AB80
{
    Entry_140C2AB80* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the array to hold at least nRequired elements.
// 0x0000000140C2AB80
void Vector_140C2AB80::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        Entry_140C2AB80* pNew = (Entry_140C2AB80*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140C2AB80), 0x10);
        Entry_140C2AB80* pOut = pNew;
        Entry_140C2AB80* pEnd = pData + nSize;
        for (Entry_140C2AB80* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_140C2AB80(static_cast<Entry_140C2AB80&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140C2AB80* p = pData; p != pEnd; ++p)
                p->~Entry_140C2AB80();
            if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
