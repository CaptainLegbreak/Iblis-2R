struct ScopeExit_14106A740
{
    ~ScopeExit_14106A740();   // 0x000000014106A740
    unsigned char aData[0x28];
};

struct Array_14106FEC0
{
    ScopeExit_14106A740* pData;
    unsigned long long nCount;
};

// Destroys every element and empties the array, keeping its storage.
// 0x000000014106FEC0
void sub_000000014106FEC0(Array_14106FEC0* pArray)
{
    ScopeExit_14106A740* pEnd = pArray->pData + pArray->nCount;
    for (ScopeExit_14106A740* pElement = pArray->pData; pElement != pEnd; ++pElement)
        pElement->~ScopeExit_14106A740();
    pArray->nCount = 0;
}
