struct Table_141022240
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    const int* pValues;                     // 0x10
    unsigned int nCount;                    // 0x18
};
struct D2Buffer141022C80Strc;
bool sub_00000001410291C0(D2Buffer141022C80Strc* pOut, Table_141022240* pTable, void* pThird, void* pFourth, void* pFifth, int nValue, void* pSeventh, void* pEighth, bool bFlag);   // 0x00000001410291C0
void sub_0000000141022C80(D2Buffer141022C80Strc* pOut);   // 0x0000000141022C80

// Hands the indexed value of a complete table on to the converter; when the table is missing, incomplete or the index is out of range, or the converter declines, clears the output instead.
// 0x0000000141022240
void sub_0000000141022240(D2Buffer141022C80Strc* pOut, Table_141022240* pTable, void* pThird, void* pFourth, void* pFifth, unsigned int nIndex, void* pSeventh, void* pEighth)
{
    if (pTable && pTable->pFirst && pTable->pSecond && nIndex < pTable->nCount)
    {
        int nValue = pTable->pValues[nIndex];
        if (sub_00000001410291C0(pOut, pTable, pThird, pFourth, pFifth, nValue, pSeventh, pEighth, true))
            return;
    }
    sub_0000000141022C80(pOut);
}
