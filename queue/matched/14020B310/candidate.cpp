// iblis: std:c++17
// Resizes the owner's array of 0x24-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_14020B310
{
    unsigned long long a00[4];      // 0x00
    unsigned int n20;               // 0x20
};
#pragma pack(pop)

struct Array_14020B310
{
    Element_14020B310* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array;
void sub_000000014020A500(Array* pThis, unsigned long long nCount);   // 0x000000014020A500

inline void Erase_14020B310(Array_14020B310* pArray, Element_14020B310* pFirst, Element_14020B310* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_14020B310));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_14020B310
{
    void* pUnknown00;                       // 0x00
    Array_14020B310* pArray;          // 0x08

    Element_14020B310* sub_000000014020B310(const unsigned long long& nSize);
};

// 0x000000014020B310
Element_14020B310* Owner_14020B310::sub_000000014020B310(const unsigned long long& nSize)
{
    Array_14020B310* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_14020B310(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_000000014020A500(reinterpret_cast<Array*>(pVec), nNew);
        for (Element_14020B310* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_14020B310();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
