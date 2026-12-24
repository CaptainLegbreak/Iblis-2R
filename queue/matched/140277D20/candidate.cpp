// iblis: std:c++17
// Resizes the owner's array of 0x78-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

struct Element_140277D20
{
    unsigned long long a00[15];     // 0x00
};

struct Array_140277D20
{
    Element_140277D20* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_0000000140277530;
void sub_0000000140277530(Grow_0000000140277530* pThis, unsigned long long nCount);   // 0x0000000140277530

inline void Erase_140277D20(Array_140277D20* pArray, Element_140277D20* pFirst, Element_140277D20* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140277D20));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140277D20
{
    void* pUnknown00;                       // 0x00
    Array_140277D20* pArray;          // 0x08

    Element_140277D20* sub_0000000140277D20(const unsigned long long& nSize);
};

// 0x0000000140277D20
Element_140277D20* Owner_140277D20::sub_0000000140277D20(const unsigned long long& nSize)
{
    Array_140277D20* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140277D20(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_0000000140277530(reinterpret_cast<Grow_0000000140277530*>(pVec), nNew);
        for (Element_140277D20* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140277D20();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
