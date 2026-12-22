// iblis: std:c++17
// Resizes the owner's array of 0x60-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_1402A6570
{
    unsigned long long a00[12];     // 0x00
};
#pragma pack(pop)

struct Grow_00000001402A5720
{
    Element_1402A6570* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Array_14024D110
{
    void sub_00000001402A5720(unsigned long long nCount);   // 0x00000001402A5720
};

inline void Erase_1402A6570(Grow_00000001402A5720* pArray, Element_1402A6570* pFirst, Element_1402A6570* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_1402A6570));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_1402A6570
{
    void* pUnknown00;                       // 0x00
    Grow_00000001402A5720* pArray;          // 0x08

    Element_1402A6570* sub_00000001402A6570(const unsigned long long& nSize);
};

// 0x00000001402A6570
Element_1402A6570* Owner_1402A6570::sub_00000001402A6570(const unsigned long long& nSize)
{
    Grow_00000001402A5720* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_1402A6570(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        reinterpret_cast<Array_14024D110*>(pVec)->sub_00000001402A5720(nNew);
        for (Element_1402A6570* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_1402A6570();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
