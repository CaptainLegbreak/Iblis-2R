// iblis: std:c++17
// Resizes the owner's array of 0x78-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

struct Element_1402BFAC0
{
    unsigned long long a00[15];     // 0x00
};

struct Array_1402BFAC0
{
    Element_1402BFAC0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_00000001402BF1C0;
void sub_00000001402BF1C0(Grow_00000001402BF1C0* pThis, unsigned long long nCount);   // 0x00000001402BF1C0

inline void Erase_1402BFAC0(Array_1402BFAC0* pArray, Element_1402BFAC0* pFirst, Element_1402BFAC0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_1402BFAC0));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_1402BFAC0
{
    void* pUnknown00;                       // 0x00
    Array_1402BFAC0* pArray;          // 0x08

    Element_1402BFAC0* sub_00000001402BFAC0(const unsigned long long& nSize);
};

// 0x00000001402BFAC0
Element_1402BFAC0* Owner_1402BFAC0::sub_00000001402BFAC0(const unsigned long long& nSize)
{
    Array_1402BFAC0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_1402BFAC0(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_00000001402BF1C0(reinterpret_cast<Grow_00000001402BF1C0*>(pVec), nNew);
        for (Element_1402BFAC0* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_1402BFAC0();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
