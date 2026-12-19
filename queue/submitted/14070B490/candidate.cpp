// Ported by tools/clone_port.py from the verified 0x00000001400AD110 (sub_00000001400AD110): the same code once relocations are masked.
struct Array_00000001400AD110
{
    int* pData;                                 // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_00000001400AD4E0(Array_00000001400AD110* pArray, unsigned long long nCapacity);   // 0x00000001400AD4E0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Appends a value, growing by one slot when full; a value that lives inside the array itself is re-read from its
// new place after the grow.
// 0x000000014070B490
void sub_000000014070B490(Array_00000001400AD110* pArray, const int& nValue)
{
    unsigned long long nIndex = &nValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001400AD4E0(pArray, pArray->nCapacity + 1);
    int* pSlot = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = nValue;
    ++pArray->nCount;
}
