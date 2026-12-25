// What a stored function needs: its size, its alignment, and whether it can be copied as bytes.
struct Layout_140066F60
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlignment;          // 0x08
    bool bTrivial;                          // 0x10
};

// 0x0000000140066F60
Layout_140066F60* sub_0000000140066F60(void* pThis, Layout_140066F60* pResult)
{
    pResult->nSize = 0x10;
    pResult->nAlignment = 8;
    pResult->bTrivial = true;
    return pResult;
}
