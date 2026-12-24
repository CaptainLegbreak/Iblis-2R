#include <new>

struct IAllocator_415AEB00
{
    virtual void Unknown00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

__forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Array_1409B9CC0
{
    void** pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
            unsigned long long nNew = nRequired;
            nNew = BlzMax(nNew, nGrown);
            nCapacity = nNew;
            void** pNewData = (void**)sub_0000000140B3AC60()->Alloc(nNew * sizeof(void*), 0x10);
            void** pDest = pNewData;
            for (void** p = pData, **pEnd = pData + nCount; p != pEnd; ++p, ++pDest)
                *pDest = *p;
            if (!bNotOwned)
            {
                void** pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            pData = pNewData;
            bNotOwned = 0;
        }
    }
};

// Appends a pointer; the value may live inside the array itself, so it is found again after growing.
// 0x00000001409B9CC0
void sub_00000001409B9CC0(Array_1409B9CC0* pArray, void* const* pValue)
{
    long long nIndex = pValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        pArray->Reserve(pArray->nCapacity + 1);
    void** pDest = &pArray->pData[pArray->nCount];
    if ((unsigned long long)nIndex < pArray->nCount)
        *pDest = pArray->pData[nIndex];
    else
        *pDest = *pValue;
    ++pArray->nCount;
}
