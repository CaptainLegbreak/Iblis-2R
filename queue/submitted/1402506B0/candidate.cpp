// iblis: std:c++17
// Resizes the owner's array of 0x24-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_1402506B0
{
    unsigned long long a00[4];      // 0x00
    unsigned int n20;               // 0x20
};
#pragma pack(pop)

struct Array_1402506B0
{
    Element_1402506B0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array;
void sub_000000014024F8A0(Array* pThis, unsigned long long nCount);   // 0x000000014024F8A0

inline void Erase_1402506B0(Array_1402506B0* pArray, Element_1402506B0* pFirst, Element_1402506B0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_1402506B0));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_1402506B0
{
    void* pUnknown00;                       // 0x00
    Array_1402506B0* pArray;          // 0x08

    Element_1402506B0* sub_00000001402506B0(const unsigned long long& nSize);
};

// 0x00000001402506B0
Element_1402506B0* Owner_1402506B0::sub_00000001402506B0(const unsigned long long& nSize)
{
    Array_1402506B0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_1402506B0(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_000000014024F8A0(reinterpret_cast<Array*>(pVec), nNew);
        for (Element_1402506B0* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_1402506B0();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
