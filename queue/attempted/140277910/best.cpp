// iblis: std:c++17
// Resizes the owner's array of 0x78-byte records, setting up the ones it adds, and returns the data.
#include <cstring>
#include <new>
#include <cstring>

#pragma pack(push, 4)
struct Element_140277910
{
    unsigned short nFirst;          // 0x00
    unsigned short nLast;           // 0x02
    unsigned char aRest[0x74];      // 0x04

    Element_140277910()
    {
        memset(aRest, 0, sizeof(aRest));
        nFirst = 0;
        nLast = 0xFFFF;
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

struct Grow_0000000140277530;
void sub_0000000140277530(Grow_0000000140277530* pThis, unsigned long long nCount);   // 0x0000000140277530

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
        sub_0000000140277530(reinterpret_cast<Grow_0000000140277530*>(pVec), nNew);
        for (Element_140277910* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140277910();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
