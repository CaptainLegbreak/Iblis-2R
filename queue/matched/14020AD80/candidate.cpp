// iblis: std:c++17
// Resizes the owner's array of 0x44-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_14020AD80
{
    unsigned long long a00[8];      // 0x00
    unsigned int n40;               // 0x40
};
#pragma pack(pop)

struct Grow_000000014020A8C0
{
    Element_14020AD80* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array_140207DC0
{
    void Reserve(unsigned long long nCount);   // 0x000000014020A8C0
};

inline void Erase_14020AD80(Grow_000000014020A8C0* pArray, Element_14020AD80* pFirst, Element_14020AD80* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_14020AD80));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_14020AD80
{
    void* pUnknown00;                       // 0x00
    Grow_000000014020A8C0* pArray;          // 0x08

    Element_14020AD80* sub_000000014020AD80(const unsigned long long& nSize);
};

// 0x000000014020AD80
Element_14020AD80* Owner_14020AD80::sub_000000014020AD80(const unsigned long long& nSize)
{
    Grow_000000014020A8C0* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_14020AD80(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        reinterpret_cast<Array_140207DC0*>(pVec)->Reserve(nNew);
        for (Element_14020AD80* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_14020AD80();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
