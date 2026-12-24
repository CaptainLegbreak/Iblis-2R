// iblis: std:c++17
// Resizes the owner's array of 0x94-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_140278130
{
    unsigned long long a00[18];     // 0x00
    unsigned int n90;               // 0x90
};
#pragma pack(pop)

struct Array_140278130
{
    Element_140278130* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_0000000140277670;
void sub_0000000140277670(Grow_0000000140277670* pThis, unsigned long long nCount);   // 0x0000000140277670

inline void Erase_140278130(Array_140278130* pArray, Element_140278130* pFirst, Element_140278130* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140278130));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140278130
{
    void* pUnknown00;                       // 0x00
    Array_140278130* pArray;          // 0x08

    Element_140278130* sub_0000000140278130(const unsigned long long& nSize);
};

// 0x0000000140278130
Element_140278130* Owner_140278130::sub_0000000140278130(const unsigned long long& nSize)
{
    Array_140278130* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140278130(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_0000000140277670(reinterpret_cast<Grow_0000000140277670*>(pVec), nNew);
        for (Element_140278130* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140278130();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
