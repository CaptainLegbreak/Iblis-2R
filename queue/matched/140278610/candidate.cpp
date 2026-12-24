#include <string.h>
#include <new>

// Only the field initialized to -1 has been identified in this record.
struct Element_140278610
{
    char aPrefix[0x2FC];
    int nIndex;
    char aTail[0x4];
};

struct Vector_0000000140277010
{
    void Reserve(unsigned long long nRequired);   // 0x0000000140277010
    Element_140278610* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;
};

inline void Erase_140278610(Vector_0000000140277010* pArray, Element_140278610* pFirst, Element_140278610* pLast)
{
    if (pFirst != pLast)
    {
        auto pEnd = pArray->pData + pArray->nSize;
        auto nCount = pEnd - pLast;
        memcpy(pFirst, pLast, nCount * sizeof(Element_140278610));
        pArray->nSize = pFirst + nCount - pArray->pData;
    }
}

inline void Resize_140278610(Vector_0000000140277010* pArray, unsigned long long nSize)
{
    if (nSize < pArray->nSize)
        Erase_140278610(pArray, pArray->pData + nSize, pArray->pData + pArray->nSize);
    else if (nSize > pArray->nSize)
    {
        pArray->Reserve(nSize);
        auto p = pArray->pData + pArray->nSize;
        auto pEnd = pArray->pData + nSize;
        while (p != pEnd)
        {
            new (p) Element_140278610();
            p->nIndex = -1;
            ++p;
        }
        pArray->nSize = nSize;
    }
}

struct Context_140278610
{
    void* pUnknown;
    Vector_0000000140277010* pArray;
};

// Resize the array and return its storage.
// 0x0000000140278610
Element_140278610* sub_0000000140278610(Context_140278610* pContext, const unsigned long long* pCount)
{
    Resize_140278610(pContext->pArray, *pCount);
    return pContext->pArray->pData;
}
