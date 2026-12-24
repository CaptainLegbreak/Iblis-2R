// 0x00000001408F6B30  appends an 8-byte value to the array at +0xA0 (safe when the value lives in the array
// itself) and returns the owner

struct Array_00000001408A96D0
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};

void sub_0000000140906640(Array_00000001408A96D0* self,unsigned long long count);   // 0x0000000140906640

inline void PushBack_1408F6B30(Array_00000001408A96D0* pArray, void* const& rValue)
{
    unsigned long long nIndex = &rValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_0000000140906640(pArray, pArray->nCapacity + 1);
    void** pDest = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        *pDest = pArray->pData[nIndex];
    else
        *pDest = rValue;
    ++pArray->nCount;
}

struct Element
{
    char aPad0[0xA0];
    Array_00000001408A96D0 tArray;                     // 0xA0
};

// 0x00000001408F6B30
Element* sub_00000001408F6B30(Element* pOwner, void* pValue)
{
    PushBack_1408F6B30(&pOwner->tArray, pValue);
    return pOwner;
}
