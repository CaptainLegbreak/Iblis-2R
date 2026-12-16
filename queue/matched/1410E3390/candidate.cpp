struct Element_1410E3390
{
    char aData[0x40];
};

struct Array_1410E3390
{
    Element_1410E3390* pData;               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_00000001410E3610(Array_1410E3390* pArray, unsigned int nCapacity);   // 0x00000001410E3610
void sub_0000000140EFFCC0(Element_1410E3390* pSource, Element_1410E3390* pDest);   // 0x0000000140EFFCC0

struct Owner_1410E3390
{
    char unk0x00[0x28];
    Element_1410E3390* pSource;             // 0x28
    unsigned int nSourceCount;              // 0x30
    char unk0x34[0x04];
    Array_1410E3390 tCopy;                  // 0x38
};

inline bool Resize_1410E3390(Array_1410E3390* pArray, unsigned int nSize)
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
        if (!sub_00000001410E3610(pArray, nNewCapacity))
            return false;
    }
set:
    pArray->nSize = nSize;
    return true;
}

// Sizes the copy array to the source count, then copies each source element into it.
// 0x00000001410E3390
void sub_00000001410E3390(Owner_1410E3390* pThis)
{
    unsigned int nCount = pThis->nSourceCount;
    if (!nCount)
        return;
    Resize_1410E3390(&pThis->tCopy, nCount);
    for (unsigned int i = 0; i < pThis->nSourceCount; ++i)
        sub_0000000140EFFCC0(&pThis->pSource[i], &pThis->tCopy.pData[i]);
}
