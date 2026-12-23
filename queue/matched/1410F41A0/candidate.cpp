struct ScopeExit_1410EEA20
{
    ~ScopeExit_1410EEA20();   // 0x00000001410EEA20
    unsigned char aData[0x28];
};

struct Array_1410F41A0
{
    ScopeExit_1410EEA20* pData;
    unsigned long long nCount;
};

// Destroys every element and empties the array, keeping its storage.
// 0x00000001410F41A0
void sub_00000001410F41A0(Array_1410F41A0* pArray)
{
    ScopeExit_1410EEA20* pEnd = pArray->pData + pArray->nCount;
    for (ScopeExit_1410EEA20* pElement = pArray->pData; pElement != pEnd; ++pElement)
        pElement->~ScopeExit_1410EEA20();
    pArray->nCount = 0;
}
