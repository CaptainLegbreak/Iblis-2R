#include <new>

struct IAllocator_140BB4BD0
{
    virtual void Unknown00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* pMemory);
};
IAllocator_140BB4BD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A 32-byte entry; a new one starts all zero.
struct Entry_140A5A260
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18

    Entry_140A5A260() : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr) {}
};

struct Array_140A5A260
{
    Entry_140A5A260* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nGrow = nCapacity >> 1;
            if (nCapacity + nGrow < nRequired)
                nGrow = nRequired - nCapacity;
            unsigned long long nNew = nCapacity + nGrow;
            nCapacity = nNew;
            Entry_140A5A260* pNewData = (Entry_140A5A260*)sub_0000000140BB4BD0()->Alloc(nNew * sizeof(Entry_140A5A260), 0x10);
            Entry_140A5A260* pDest = pNewData;
            for (Entry_140A5A260* p = pData, *pEnd = pData + nCount; p != pEnd; ++p, ++pDest)
                new (pDest) Entry_140A5A260(*p);
            if (!bNotOwned)
            {
                Entry_140A5A260* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            pData = pNewData;
            bNotOwned = 0;
        }
    }
};

// Appends a zeroed entry, growing the storage when it is full.
// 0x0000000140A5A260
void sub_0000000140A5A260(Array_140A5A260* pArray)
{
    if (pArray->nCount == pArray->nCapacity)
        pArray->Reserve(pArray->nCount + 1);
    new (&pArray->pData[pArray->nCount]) Entry_140A5A260();
    ++pArray->nCount;
}
