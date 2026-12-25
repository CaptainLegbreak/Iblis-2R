// iblis: std:c++17
// Resizes the owner's array of 0x44-byte records, setting up the ones it adds, and returns the data.
#include <cstring>
#include <new>
#include <cstring>

#pragma pack(push, 4)
struct Element_140277910
{
    unsigned short nFirst;          // 0x00
    unsigned short nLast;           // 0x02
    struct Pair { int a; int b; };
    Pair aRest[8];                  // 0x04

    Element_140277910()
    {
        aRest[0].a = 0; aRest[0].b = 0;
        aRest[1].a = 0; aRest[1].b = 0;
        aRest[2].a = 0; aRest[2].b = 0;
        aRest[3].a = 0; aRest[3].b = 0;
        aRest[4].a = 0; aRest[4].b = 0;
        aRest[5].a = 0; aRest[5].b = 0;
        aRest[6].a = 0; aRest[6].b = 0;
        aRest[7].a = 0; aRest[7].b = 0;
        nFirst = 0; nLast = 0xFFFF;
    }
};
#pragma pack(pop)

struct Array_140277910
{
    Element_140277910* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array_140207DC0
{
    void Reserve(unsigned long long nCount);   // 0x000000014020A8C0
};

inline void Erase_140277910(Array_140277910* pArray, Element_140277910* pFirst, Element_140277910* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140277910));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140277910
{
    void* pUnknown00;                       // 0x00
    Array_140277910* pArray;          // 0x08

    Element_140277910* sub_0000000140277910(const unsigned long long& nSize);
};

// 0x0000000140277910
Element_140277910* Owner_140277910::sub_0000000140277910(const unsigned long long& nSize)
{
    Array_140277910* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140277910(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        reinterpret_cast<Array_140207DC0*>(pVec)->Reserve(nNew);
        for (Element_140277910* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140277910();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
