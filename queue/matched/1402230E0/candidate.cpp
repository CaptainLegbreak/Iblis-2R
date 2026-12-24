#include <string.h>
#include <new>

// Only the field initialized to -1 has been identified in this record.
struct Element_1402230E0
{
    char aPrefix[0x90];
    int nIndex;
    char aTail[0x138];
};

struct Grow_0000000140221850
{
    Element_1402230E0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;
};
void sub_0000000140221850(Grow_0000000140221850* pThis, unsigned long long nCount);   // 0x0000000140221850

inline void Erase_1402230E0(Grow_0000000140221850* pArray, Element_1402230E0* pFirst, Element_1402230E0* pLast)
{
    if (pFirst != pLast)
    {
        auto pEnd = pArray->pData + pArray->nSize;
        auto nCount = pEnd - pLast;
        memcpy(pFirst, pLast, nCount * sizeof(Element_1402230E0));
        pArray->nSize = pFirst + nCount - pArray->pData;
    }
}

inline void Resize_1402230E0(Grow_0000000140221850* pArray, unsigned long long nSize)
{
    if (nSize < pArray->nSize)
        Erase_1402230E0(pArray, pArray->pData + nSize, pArray->pData + pArray->nSize);
    else if (nSize > pArray->nSize)
    {
        sub_0000000140221850(pArray, nSize);
        auto p = pArray->pData + pArray->nSize;
        auto pEnd = pArray->pData + nSize;
        while (p != pEnd)
        {
            new (p) Element_1402230E0();
            p->nIndex = -1;
            ++p;
        }
        pArray->nSize = nSize;
    }
}

struct Context_1402230E0
{
    void* pUnknown;
    Grow_0000000140221850* pArray;
};

// Resize the array and return its storage.
// 0x00000001402230E0
Element_1402230E0* sub_00000001402230E0(Context_1402230E0* pContext, const unsigned long long* pCount)
{
    Resize_1402230E0(pContext->pArray, *pCount);
    return pContext->pArray->pData;
}
