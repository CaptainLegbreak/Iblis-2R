// Appends one pointer-sized value to the array at +0x20 and returns the owner (stream-style operator).
struct Array_1407E3E50 { void** pData; unsigned long long nSize; unsigned long long nCapacity; };
void sub_000000014081A580(Array_1407E3E50* pArray, unsigned long long nNewCapacity);   // 0x000000014081A580
struct Owner_1407E3E50 { unsigned char pad[0x20]; Array_1407E3E50 tArray; };

inline unsigned long long Capacity_1407E3E50(const Array_1407E3E50* pArray) { return pArray->nCapacity & 0x7FFFFFFFFFFFFFFFull; }

inline void Push_1407E3E50(Array_1407E3E50* pArray, void* const& rValue)
{
    unsigned long long nIndex = &rValue - (void* const*)pArray->pData;
    if (pArray->nSize == Capacity_1407E3E50(pArray))
        sub_000000014081A580(pArray, Capacity_1407E3E50(pArray) + 1);
    void** pSlot = &pArray->pData[pArray->nSize];
    if (nIndex < pArray->nSize)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = rValue;
    ++pArray->nSize;
}

// 0x00000001407E3E50
Owner_1407E3E50* sub_00000001407E3E50(Owner_1407E3E50* pOwner, void* pValue)
{
    Push_1407E3E50(&pOwner->tArray, pValue);
    return pOwner;
}
