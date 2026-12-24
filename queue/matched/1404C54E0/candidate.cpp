#include <tuple>
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

#pragma pack(push, 4)
struct Entry_1404C54E0
{
    void* a; float b;
};
#pragma pack(pop)

struct Vector_00000001404C54E0
{
    Entry_1404C54E0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x00000001404C54E0
void Vector_00000001404C54E0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_1404C54E0* pNew = (Entry_1404C54E0*)pfnAllocate(pAllocator, nNew * sizeof(Entry_1404C54E0), 16);
        Entry_1404C54E0* pOut = pNew;
        Entry_1404C54E0* pEnd = pData + nSize;
        for (Entry_1404C54E0* p = pData; p != pEnd; ++pOut, ++p)
            { pOut->a = p->a; pOut->b = p->b; }
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
