// Appends one pointer-sized value to the array at +0x20 and returns the owner (stream-style operator).
struct Array_140855000 { void** pData; unsigned long long nSize; unsigned long long nCapacity; };
void sub_000000014088B980(Array_140855000* pArray, unsigned long long nNewCapacity);   // 0x000000014088B980
struct Owner_140855000 { unsigned char pad[0x20]; Array_140855000 tArray; };

inline unsigned long long Capacity_140855000(const Array_140855000* pArray) { return pArray->nCapacity & 0x7FFFFFFFFFFFFFFFull; }

inline void Push_140855000(Array_140855000* pArray, void* const& rValue)
{
    unsigned long long nIndex = &rValue - (void* const*)pArray->pData;
    if (pArray->nSize == Capacity_140855000(pArray))
        sub_000000014088B980(pArray, Capacity_140855000(pArray) + 1);
    void** pSlot = &pArray->pData[pArray->nSize];
    if (nIndex < pArray->nSize)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = rValue;
    ++pArray->nSize;
}

// 0x0000000140855000
Owner_140855000* sub_0000000140855000(Owner_140855000* pOwner, void* pValue)
{
    Push_140855000(&pOwner->tArray, pValue);
    return pOwner;
}
