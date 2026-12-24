// iblis: std:c++17
// Resizes the owner's array of 0x34-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_14020B620
{
    unsigned long long a00[6];      // 0x00
    unsigned int n30;               // 0x30
};
#pragma pack(pop)

struct Array_14020B620
{
    Element_14020B620* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_000000014020A960;
void sub_000000014020A960(Grow_000000014020A960* pThis, unsigned long long nCount);   // 0x000000014020A960

inline void Erase_14020B620(Array_14020B620* pArray, Element_14020B620* pFirst, Element_14020B620* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_14020B620));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_14020B620
{
    void* pUnknown00;                       // 0x00
    Array_14020B620* pArray;          // 0x08

    Element_14020B620* sub_000000014020B620(const unsigned long long& nSize);
};

// 0x000000014020B620
Element_14020B620* Owner_14020B620::sub_000000014020B620(const unsigned long long& nSize)
{
    Array_14020B620* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_14020B620(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_000000014020A960(reinterpret_cast<Grow_000000014020A960*>(pVec), nNew);
        for (Element_14020B620* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_14020B620();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
