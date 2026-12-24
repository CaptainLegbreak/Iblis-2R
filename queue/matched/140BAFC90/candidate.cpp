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

struct Array_140BAFC90
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    ~Array_140BAFC90();   // 0x0000000140BAFDD0
};

struct Entry_140BAFC90
{
    unsigned long long n00;                 // 0x00
    Array_140BAFC90 t08;                            // 0x08

    Entry_140BAFC90(Entry_140BAFC90&& tOther);   // 0x0000000140BAFFE0
};

struct Vector_140BAFC90
{
    Entry_140BAFC90* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the array to hold at least nRequired elements.
// 0x0000000140BAFC90
void Vector_140BAFC90::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        Entry_140BAFC90* pNew = (Entry_140BAFC90*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140BAFC90), 0x10);
        Entry_140BAFC90* pOut = pNew;
        Entry_140BAFC90* pEnd = pData + nSize;
        for (Entry_140BAFC90* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_140BAFC90(static_cast<Entry_140BAFC90&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140BAFC90* p = pData; p != pEnd; ++p)
                p->~Entry_140BAFC90();
            if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
