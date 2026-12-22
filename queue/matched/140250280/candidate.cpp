// iblis: std:c++17
// Resizes the owner's array of 0x84-byte records, zeroing the ones it adds, and returns the data.
#include <cstring>
#include <new>

#pragma pack(push, 4)
struct Element_140250280
{
    unsigned long long a00[16];     // 0x00
    unsigned int n80;               // 0x80
};
#pragma pack(pop)

struct Array_140250280
{
    Element_140250280* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

struct Grow_000000014024F800;
void sub_000000014024F800(Grow_000000014024F800* pThis, unsigned long long nCount);   // 0x000000014024F800

inline void Erase_140250280(Array_140250280* pArray, Element_140250280* pFirst, Element_140250280* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nSize) - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(Element_140250280));
        pArray->nSize = (pFirst + nTail) - pArray->pData;
    }
}

struct Owner_140250280
{
    void* pUnknown00;                       // 0x00
    Array_140250280* pArray;          // 0x08

    Element_140250280* sub_0000000140250280(const unsigned long long& nSize);
};

// 0x0000000140250280
Element_140250280* Owner_140250280::sub_0000000140250280(const unsigned long long& nSize)
{
    Array_140250280* pVec = pArray;
    const unsigned long long nNew = nSize;
    if (nNew < pVec->nSize)
    {
        Erase_140250280(pVec, pVec->pData + nNew, pVec->pData + pVec->nSize);
    }
    else if (nNew > pVec->nSize)
    {
        sub_000000014024F800(reinterpret_cast<Grow_000000014024F800*>(pVec), nNew);
        for (Element_140250280* p = pVec->pData + pVec->nSize, *pEnd = pVec->pData + nNew; p != pEnd; ++p)
            ::new (p) Element_140250280();
        pVec->nSize = nNew;
    }
    return pArray->pData;
}
