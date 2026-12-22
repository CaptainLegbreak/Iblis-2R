struct Grow_000000014008DE20
{
    void** pData;                                            // 0x00
    unsigned long long nSize;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bExternal : 1;
};

void sub_000000014008DE20(Grow_000000014008DE20* pArray, unsigned long long nCapacity);   // 0x000000014008DE20

// Appends a value, growing by one slot when full; a value that lives inside the array itself is re-read from its
// new place after the grow.
// 0x000000014008D8A0
void sub_000000014008D8A0(Grow_000000014008DE20* pArray, void* const& pValue)
{
    unsigned long long nIndex = &pValue - pArray->pData;
    if (pArray->nSize == pArray->nCapacity)
        sub_000000014008DE20(pArray, pArray->nCapacity + 1);
    void** pSlot = &pArray->pData[pArray->nSize];
    if (nIndex < pArray->nSize)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = pValue;
    ++pArray->nSize;
}
