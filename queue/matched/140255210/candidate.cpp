// iblis: std:c++17
// Resizes the owner's array of 0x1C-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_140255210
{
    unsigned long long a00[3];      // 0x00
    unsigned int n18;               // 0x18
};
#pragma pack(pop)

struct Array_140255210
{
    Element_140255210* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array;
void sub_0000000140255040(Array* pThis, unsigned long long nCount);   // 0x0000000140255040

inline void Erase_140255210(Array_140255210* pArray, Element_140255210* pFirst, Element_140255210* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140255210));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140255210
{
    void* pUnknown00;                       // 0x00
    Array_140255210* pArray;          // 0x08

    Element_140255210* sub_0000000140255210(const unsigned long long& nSize);
};

// 0x0000000140255210
Element_140255210* Owner_140255210::sub_0000000140255210(const unsigned long long& nSize)
{
    Array_140255210* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140255210(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_0000000140255040(reinterpret_cast<Array*>(pVec), nNew);
        for (Element_140255210* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140255210();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
