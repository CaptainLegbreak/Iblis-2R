// iblis: std:c++17
// Resizes the owner's array of 0x1C-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_14029CF30
{
    unsigned long long a00[3];      // 0x00
    unsigned int n18;               // 0x18
};
#pragma pack(pop)

struct Array_14029CF30
{
    Element_14029CF30* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array;
void sub_000000014029CD60(Array* pThis, unsigned long long nCount);   // 0x000000014029CD60

inline void Erase_14029CF30(Array_14029CF30* pArray, Element_14029CF30* pFirst, Element_14029CF30* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_14029CF30));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_14029CF30
{
    void* pUnknown00;                       // 0x00
    Array_14029CF30* pArray;          // 0x08

    Element_14029CF30* sub_000000014029CF30(const unsigned long long& nSize);
};

// 0x000000014029CF30
Element_14029CF30* Owner_14029CF30::sub_000000014029CF30(const unsigned long long& nSize)
{
    Array_14029CF30* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_14029CF30(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_000000014029CD60(reinterpret_cast<Array*>(pVec), nNew);
        for (Element_14029CF30* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_14029CF30();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
