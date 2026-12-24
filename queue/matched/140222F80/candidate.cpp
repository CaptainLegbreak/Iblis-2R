// iblis: std:c++17
// Resizes the owner's array of 0x2C-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_140220CE0
{
    unsigned long long a0[4];      // 0x00
    unsigned long long n20;        // 0x20
    unsigned int n28;              // 0x28
};
#pragma pack(pop)

struct Grow_0000000140221DF0
{
    Element_140220CE0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

void sub_0000000140221DF0(Grow_0000000140221DF0* pThis, unsigned long long nCount);   // 0x0000000140221DF0

inline void Erase_140222F80(Grow_0000000140221DF0* pArray, Element_140220CE0* pFirst, Element_140220CE0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140220CE0));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140222F80
{
    void* pUnknown00;                       // 0x00
    Grow_0000000140221DF0* pArray;          // 0x08

    Element_140220CE0* sub_0000000140222F80(const unsigned long long& nSize);
};

// 0x0000000140222F80
Element_140220CE0* Owner_140222F80::sub_0000000140222F80(const unsigned long long& nSize)
{
    Grow_0000000140221DF0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140222F80(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_0000000140221DF0(pVec, nNew);
        for (Element_140220CE0* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140220CE0();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
