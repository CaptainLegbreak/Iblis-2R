// iblis: std:c++17
// Resizes the owner's array of 0x22-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 2)
struct Element_140222BB0
{
    unsigned long long a00[4];      // 0x00
    unsigned short n20;             // 0x20
};
#pragma pack(pop)

struct Array_140222BB0
{
    Element_140222BB0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array;
void sub_0000000140221B40(Array* pThis, unsigned long long nCount);   // 0x0000000140221B40

inline void Erase_140222BB0(Array_140222BB0* pArray, Element_140222BB0* pFirst, Element_140222BB0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140222BB0));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140222BB0
{
    void* pUnknown00;                       // 0x00
    Array_140222BB0* pArray;          // 0x08

    Element_140222BB0* sub_0000000140222BB0(const unsigned long long& nSize);
};

// 0x0000000140222BB0
Element_140222BB0* Owner_140222BB0::sub_0000000140222BB0(const unsigned long long& nSize)
{
    Array_140222BB0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140222BB0(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_0000000140221B40(reinterpret_cast<Array*>(pVec), nNew);
        for (Element_140222BB0* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140222BB0();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
