// iblis: std:c++17
struct Element_140999080
{
    unsigned int nKey;          // 0x00
    char aData[0x14 - 4];       // 0x04
};

struct Array_140999080
{
    Element_140999080* pData;        // 0x00
    unsigned long long nCount; // 0x08
    long long nCapacity;       // 0x10
};

inline Element_140999080* LowerBound_140999080(Element_140999080* pFirst, Element_140999080* pLast, const unsigned int& nKey)
{
    while (pFirst != pLast)
    {
        Element_140999080* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nKey < nKey)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

// Finds the element with this key in the sorted array (lower_bound, then an equality check);
// returns the end of the array when there is none.
// 0x0000000140999080
Element_140999080* sub_0000000140999080(Array_140999080* pArray, const unsigned int* pKey)
{
    Element_140999080* pEnd = pArray->pData + pArray->nCount;
    Element_140999080* pFirst = LowerBound_140999080(pArray->pData, pEnd, *pKey);
    Element_140999080* pResult = pEnd;
    if (pFirst == pEnd || !(*pKey < pFirst->nKey))
        pResult = pFirst;
    return pResult;
}
