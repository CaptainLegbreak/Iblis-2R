// iblis: std:c++17
// Resizes the owner's array of 0x30-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_140269790
{
    unsigned long long a00[6];      // 0x00
};
#pragma pack(pop)

struct Array_140269790
{
    Element_140269790* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array;
void sub_0000000140268910(Array* pThis, unsigned long long nCount);   // 0x0000000140268910

inline void Erase_140269790(Array_140269790* pArray, Element_140269790* pFirst, Element_140269790* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140269790));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140269790
{
    void* pUnknown00;                       // 0x00
    Array_140269790* pArray;          // 0x08

    Element_140269790* sub_0000000140269790(const unsigned long long& nSize);
};

// 0x0000000140269790
Element_140269790* Owner_140269790::sub_0000000140269790(const unsigned long long& nSize)
{
    Array_140269790* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140269790(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_0000000140268910(reinterpret_cast<Array*>(pVec), nNew);
        for (Element_140269790* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140269790();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
