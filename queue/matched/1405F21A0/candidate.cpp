struct Grow_00000001401F2980
{
    void** pData;                                            // 0x00
    unsigned long long nSize;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bExternal : 1;
};

void sub_00000001401F2980(Grow_00000001401F2980* pArray, unsigned long long nCapacity);   // 0x00000001401F2980

// Appends a value, growing by one slot when full; a value that lives inside the array itself is re-read from its
// new place after the grow.
// 0x00000001405F21A0
void sub_00000001405F21A0(Grow_00000001401F2980* pArray, void* const& pValue)
{
    unsigned long long nIndex = &pValue - pArray->pData;
    if (pArray->nSize == pArray->nCapacity)
        sub_00000001401F2980(pArray, pArray->nCapacity + 1);
    void** pSlot = &pArray->pData[pArray->nSize];
    if (nIndex < pArray->nSize)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = pValue;
    ++pArray->nSize;
}
