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

// A 0x58-byte element led by a string whose storage it owns unless the capacity is negative; 0x1404B0A80 moves it.
struct Inner_1404B0A80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aRest[0x40];

    Inner_1404B0A80(Inner_1404B0A80&& other);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_14059C1B0
{
    Inner_1404B0A80* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x000000014059C1B0
void Vector_14059C1B0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Inner_1404B0A80* pNew = (Inner_1404B0A80*)pfnAlloc(pAllocator, nNew * sizeof(Inner_1404B0A80), 0x10);
        Inner_1404B0A80* pDest = pNew;
        for (Inner_1404B0A80* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) Inner_1404B0A80(static_cast<Inner_1404B0A80&&>(*p));
        for (Inner_1404B0A80* pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~Inner_1404B0A80();
        if (!bNotOwned)
        {
            Inner_1404B0A80* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
