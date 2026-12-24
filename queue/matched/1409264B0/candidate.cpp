// iblis: std:c++17
struct Element_1409264B0
{
    unsigned int nKey;          // 0x00
    char aData[0x14 - 4];       // 0x04
};

struct Array_1409264B0
{
    Element_1409264B0* pData;        // 0x00
    unsigned long long nCount; // 0x08
    long long nCapacity;       // 0x10
};

inline Element_1409264B0* LowerBound_1409264B0(Element_1409264B0* pFirst, Element_1409264B0* pLast, const unsigned int& nKey)
{
    while (pFirst != pLast)
    {
        Element_1409264B0* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nKey < nKey)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

// Finds the element with this key in the sorted array (lower_bound, then an equality check);
// returns the end of the array when there is none.
// 0x00000001409264B0
Element_1409264B0* sub_00000001409264B0(Array_1409264B0* pArray, const unsigned int* pKey)
{
    Element_1409264B0* pEnd = pArray->pData + pArray->nCount;
    Element_1409264B0* pFirst = LowerBound_1409264B0(pArray->pData, pEnd, *pKey);
    Element_1409264B0* pResult = pEnd;
    if (pFirst == pEnd || !(*pKey < pFirst->nKey))
        pResult = pFirst;
    return pResult;
}
