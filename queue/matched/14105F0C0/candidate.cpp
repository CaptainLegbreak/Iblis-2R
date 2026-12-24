struct Element_14105F0C0
{
    char aData[0x40];
};

struct Array_14105F0C0
{
    Element_14105F0C0* pData;               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_000000014105F340(Array_14105F0C0* pArray, unsigned int nCapacity);   // 0x000000014105F340
void sub_0000000140E7B990(Element_14105F0C0* pSource, Element_14105F0C0* pDest);   // 0x0000000140E7B990

struct Owner_14105F0C0
{
    char unk0x00[0x28];
    Element_14105F0C0* pSource;             // 0x28
    unsigned int nSourceCount;              // 0x30
    char unk0x34[0x04];
    Array_14105F0C0 tCopy;                  // 0x38
};

inline bool Resize_14105F0C0(Array_14105F0C0* pArray, unsigned int nSize)
{
    if (nSize > pArray->nSize)
    {
        unsigned int nNewCapacity;
        if (!pArray->nCapacity)
            nNewCapacity = nSize;
        else if (nSize > pArray->nCapacity)
        {
            nNewCapacity = nSize + 8 + (nSize >> 1);
            if (nNewCapacity < nSize)
                return false;
        }
        else
            goto set;
        if (!sub_000000014105F340(pArray, nNewCapacity))
            return false;
    }
set:
    pArray->nSize = nSize;
    return true;
}

// Sizes the copy array to the source count, then copies each source element into it.
// 0x000000014105F0C0
void sub_000000014105F0C0(Owner_14105F0C0* pThis)
{
    unsigned int nCount = pThis->nSourceCount;
    if (!nCount)
        return;
    Resize_14105F0C0(&pThis->tCopy, nCount);
    for (unsigned int i = 0; i < pThis->nSourceCount; ++i)
        sub_0000000140E7B990(&pThis->pSource[i], &pThis->tCopy.pData[i]);
}
