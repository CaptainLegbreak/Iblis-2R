// iblis: std:c++17
// Resizes the owner's array of 0x9C-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_14025E4B0
{
    unsigned long long a00[19];     // 0x00
    unsigned int n98;               // 0x98
};
#pragma pack(pop)

struct Array_14025E4B0
{
    Element_14025E4B0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_000000014025D3F0;
void sub_000000014025D3F0(Grow_000000014025D3F0* pThis, unsigned long long nCount);   // 0x000000014025D3F0

inline void Erase_14025E4B0(Array_14025E4B0* pArray, Element_14025E4B0* pFirst, Element_14025E4B0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_14025E4B0));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_14025E4B0
{
    void* pUnknown00;                       // 0x00
    Array_14025E4B0* pArray;          // 0x08

    Element_14025E4B0* sub_000000014025E4B0(const unsigned long long& nSize);
};

// 0x000000014025E4B0
Element_14025E4B0* Owner_14025E4B0::sub_000000014025E4B0(const unsigned long long& nSize)
{
    Array_14025E4B0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_14025E4B0(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_000000014025D3F0(reinterpret_cast<Grow_000000014025D3F0*>(pVec), nNew);
        for (Element_14025E4B0* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_14025E4B0();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
