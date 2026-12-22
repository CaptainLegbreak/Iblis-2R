// iblis: std:c++17
// Resizes the owner's array of 0x44-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_140250120
{
    unsigned long long a00[8];      // 0x00
    unsigned int n40;               // 0x40
};
#pragma pack(pop)

struct Grow_000000014024FC60
{
    Element_140250120* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array_14024D110
{
    void Reserve(unsigned long long nCount);   // 0x000000014024FC60
};

inline void Erase_140250120(Grow_000000014024FC60* pArray, Element_140250120* pFirst, Element_140250120* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140250120));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140250120
{
    void* pUnknown00;                       // 0x00
    Grow_000000014024FC60* pArray;          // 0x08

    Element_140250120* sub_0000000140250120(const unsigned long long& nSize);
};

// 0x0000000140250120
Element_140250120* Owner_140250120::sub_0000000140250120(const unsigned long long& nSize)
{
    Grow_000000014024FC60* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140250120(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        reinterpret_cast<Array_14024D110*>(pVec)->Reserve(nNew);
        for (Element_140250120* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140250120();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
