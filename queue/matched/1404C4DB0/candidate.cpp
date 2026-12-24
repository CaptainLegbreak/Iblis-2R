// iblis: std:c++17
struct Element_1404C4DB0
{
    unsigned long long nKey;   // 0x00
    char aData[0x48 - 8];       // 0x08
};

struct Array_1404C4DB0
{
    Element_1404C4DB0* pData;        // 0x00
    unsigned long long nCount; // 0x08
    long long nCapacity;       // 0x10
};

inline Element_1404C4DB0* LowerBound_1404C4DB0(Element_1404C4DB0* pFirst, Element_1404C4DB0* pLast, const unsigned long long& nKey)
{
    while (pFirst != pLast)
    {
        Element_1404C4DB0* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nKey < nKey)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

// Finds the element with this key in the sorted array (lower_bound, then an equality check);
// returns the end of the array when there is none.
// 0x00000001404C4DB0
Element_1404C4DB0* sub_00000001404C4DB0(Array_1404C4DB0* pArray, const unsigned long long* pKey)
{
    Element_1404C4DB0* pEnd = pArray->pData + pArray->nCount;
    Element_1404C4DB0* pFirst = LowerBound_1404C4DB0(pArray->pData, pEnd, *pKey);
    Element_1404C4DB0* pResult = pEnd;
    if (pFirst == pEnd || !(*pKey < pFirst->nKey))
        pResult = pFirst;
    return pResult;
}
