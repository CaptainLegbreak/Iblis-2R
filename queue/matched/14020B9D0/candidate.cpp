struct IntArray_14020B9D0
{
    int* pData;                     // 0x00, sorted ascending
    unsigned long long nCount;      // 0x08

    int* Begin() { return pData; }
    int* End() { return pData + nCount; }
};

// The standard lower_bound: first element not less than the value.
inline int* LowerBound_14020B9D0(int* pFirst, int* pLast, const int& nValue)
{
    while (pFirst != pLast)
    {
        long long nHalf = (pLast - pFirst) / 2;
        int* pMiddle = pFirst + nHalf;
        if (*pMiddle < nValue)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

// Binary search for a value in a sorted array: -1 when it is already there, otherwise the index where it would go.
// 0x000000014020B9D0
int sub_000000014020B9D0(IntArray_14020B9D0* pArray, int nValue)
{
    int* pFound = LowerBound_14020B9D0(pArray->Begin(), pArray->End(), nValue);
    if (pFound != pArray->End() && *pFound == nValue)
        return -1;
    return static_cast<int>(pFound - pArray->Begin());
}
