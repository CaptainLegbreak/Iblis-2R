// iblis: std:c++17
// Resizes the owner's array of 0x22-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 2)
struct Element_140269A50
{
    unsigned long long a00[4];      // 0x00
    unsigned short n20;             // 0x20
};
#pragma pack(pop)

struct Array_140269A50
{
    Element_140269A50* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array;
void sub_0000000140268A20(Array* pThis, unsigned long long nCount);   // 0x0000000140268A20

inline void Erase_140269A50(Array_140269A50* pArray, Element_140269A50* pFirst, Element_140269A50* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140269A50));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140269A50
{
    void* pUnknown00;                       // 0x00
    Array_140269A50* pArray;          // 0x08

    Element_140269A50* sub_0000000140269A50(const unsigned long long& nSize);
};

// 0x0000000140269A50
Element_140269A50* Owner_140269A50::sub_0000000140269A50(const unsigned long long& nSize)
{
    Array_140269A50* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140269A50(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_0000000140268A20(reinterpret_cast<Array*>(pVec), nNew);
        for (Element_140269A50* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140269A50();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
