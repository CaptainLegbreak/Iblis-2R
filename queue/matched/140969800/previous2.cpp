// 0x0000000140969800  appends an 8-byte value to the array at +0xA0 (safe when the value lives in the array
// itself) and returns the owner

struct Array_000000014091ACE0
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};

void sub_0000000140979010(Array_000000014091ACE0* self,unsigned long long count);   // 0x0000000140979010

inline void PushBack_140969800(Array_000000014091ACE0* pArray, void* const& rValue)
{
    unsigned long long nIndex = &rValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_0000000140979010(pArray, pArray->nCapacity + 1);
    void** pDest = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        *pDest = pArray->pData[nIndex];
    else
        *pDest = rValue;
    ++pArray->nCount;
}

struct Owner_140969800
{
    char aPad0[0xA0];
    Array_000000014091ACE0 tArray;                     // 0xA0
};

// 0x0000000140969800
Owner_140969800* sub_0000000140969800(Owner_140969800* pOwner, void* pValue)
{
    PushBack_140969800(&pOwner->tArray, pValue);
    return pOwner;
}
