struct Array_00000001400AD110;
struct Array_000000014070B490
{
    int* pData;                                 // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_00000001400AD4E0(Array_00000001400AD110* pArray, unsigned long long nCapacity);   // 0x00000001400AD4E0

// Appends a value, growing by one slot when full; a value that lives inside the array itself is re-read from its
// new place after the grow.
// 0x000000014070B490
void sub_000000014070B490(Array_000000014070B490* pArray, const int& nValue)
{
    unsigned long long nIndex = &nValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001400AD4E0(reinterpret_cast<Array_00000001400AD110*>(pArray), pArray->nCapacity + 1);
    int* pSlot = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = nValue;
    ++pArray->nCount;
}
