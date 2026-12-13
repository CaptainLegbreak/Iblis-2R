struct Array_14088B230
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFlag : 1;
};

void sub_000000014088B980(Array_14088B230* pThis, unsigned long long nMinCapacity);   // 0x000000014088B980

// Appends a copy of *pValue, growing first when full; a value that lives inside the array is re-found after the grow.
// 0x000000014088B230
void sub_000000014088B230(Array_14088B230* pThis, void* const* pValue)
{
    unsigned long long nIndex = pValue - pThis->pData;
    if (pThis->nSize == pThis->nCapacity)
        sub_000000014088B980(pThis, pThis->nCapacity + 1);
    void** pSlot = pThis->pData + pThis->nSize;
    if (nIndex < pThis->nSize)
        pValue = pThis->pData + nIndex;
    *pSlot = *pValue;
    ++pThis->nSize;
}
