struct Array_14081B530
{
    void** pData;                                            // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_000000014081A580(Array_14081B530* pArray, unsigned long long nCapacity);   // 0x000000014081A580

// Appends a value, growing by one slot when full; a value that lives inside the array itself is re-read from its
// new place after the grow.
// 0x0000000140819E30
void sub_0000000140819E30(Array_14081B530* pArray, void* const& pValue)
{
    unsigned long long nIndex = &pValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_000000014081A580(pArray, pArray->nCapacity + 1);
    void** pSlot = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = pValue;
    ++pArray->nCount;
}
