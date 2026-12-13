struct Buf { void* p; unsigned stride; unsigned count; };
struct Table_14101EB10
{
    void* pFirst;
    void* pSecond;
    unsigned* pValues;
    unsigned nValues;
};
void sub_00000001410234E0(Buf* b);   // 0x00000001410234E0
bool sub_0000000141027C70(Buf* pOut, Table_14101EB10* pTable, void* a3, void* a4, void* a5, int a6, int a7, unsigned nValue);   // 0x0000000141027C70

// 0x000000014101EB10
void sub_000000014101EB10(Buf* pOut, Table_14101EB10* pTable, void* a3, void* a4, void* a5, unsigned nIndex)
{
    if (pTable && pTable->pFirst && pTable->pSecond && nIndex < pTable->nValues)
    {
        int a6, a7;
        if (sub_0000000141027C70(pOut, pTable, a3, a4, a5, a6, a7, pTable->pValues[nIndex]))
            return;
    }
    sub_00000001410234E0(pOut);
}
