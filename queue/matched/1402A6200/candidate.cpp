// iblis: std:c++17
// Resizes the owner's array of 0x9C-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_1402A6200
{
    unsigned long long a00[19];     // 0x00
    unsigned int n98;               // 0x98
};
#pragma pack(pop)

struct Array_1402A6200
{
    Element_1402A6200* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_00000001402A5140;
void sub_00000001402A5140(Grow_00000001402A5140* pThis, unsigned long long nCount);   // 0x00000001402A5140

inline void Erase_1402A6200(Array_1402A6200* pArray, Element_1402A6200* pFirst, Element_1402A6200* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_1402A6200));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_1402A6200
{
    void* pUnknown00;                       // 0x00
    Array_1402A6200* pArray;          // 0x08

    Element_1402A6200* sub_00000001402A6200(const unsigned long long& nSize);
};

// 0x00000001402A6200
Element_1402A6200* Owner_1402A6200::sub_00000001402A6200(const unsigned long long& nSize)
{
    Array_1402A6200* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_1402A6200(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_00000001402A5140(reinterpret_cast<Grow_00000001402A5140*>(pVec), nNew);
        for (Element_1402A6200* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_1402A6200();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
