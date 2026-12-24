// iblis: std:c++17
// Resizes the owner's array of 0x60-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_14025E800
{
    unsigned long long a00[12];     // 0x00
};
#pragma pack(pop)

struct Grow_000000014025D9D0
{
    Element_14025E800* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array_140207DC0
{
    void sub_000000014025D9D0(unsigned long long nCount);   // 0x000000014025D9D0
};

inline void Erase_14025E800(Grow_000000014025D9D0* pArray, Element_14025E800* pFirst, Element_14025E800* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_14025E800));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_14025E800
{
    void* pUnknown00;                       // 0x00
    Grow_000000014025D9D0* pArray;          // 0x08

    Element_14025E800* sub_000000014025E800(const unsigned long long& nSize);
};

// 0x000000014025E800
Element_14025E800* Owner_14025E800::sub_000000014025E800(const unsigned long long& nSize)
{
    Grow_000000014025D9D0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_14025E800(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        reinterpret_cast<Array_140207DC0*>(pVec)->sub_000000014025D9D0(nNew);
        for (Element_14025E800* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_14025E800();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
