struct Buf { void* p; unsigned stride; unsigned count; };
struct Table_14101E9F0
{
    void* pFirst;
    void* pSecond;
    unsigned* pValues;
    unsigned nValues;
};
void sub_0000000141022850(Buf* b);   // 0x0000000141022850
bool sub_0000000141027730(Buf* pOut, Table_14101E9F0* pTable, void* a3, void* a4, void* a5, int a6, int a7, unsigned nValue);   // 0x0000000141027730

// 0x000000014101E9F0
void sub_000000014101E9F0(Buf* pOut, Table_14101E9F0* pTable, void* a3, void* a4, void* a5, unsigned nIndex)
{
    if (pTable && pTable->pFirst && pTable->pSecond && nIndex < pTable->nValues)
    {
        int a6, a7;
        if (sub_0000000141027730(pOut, pTable, a3, a4, a5, a6, a7, pTable->pValues[nIndex]))
            return;
    }
    sub_0000000141022850(pOut);
}
