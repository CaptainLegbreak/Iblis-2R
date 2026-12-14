struct Table_141022140
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    const int* pValues;                     // 0x10
    unsigned int nCount;                    // 0x18
};
struct Out_141024780;
bool sub_0000000141029F80(Out_141024780* pOut, Table_141022140* pTable, void* pThird, void* pFourth, void* pFifth, int nValue, void* pSeventh, void* pEighth, bool bFlag);   // 0x0000000141029F80
void sub_0000000141024780(Out_141024780* pOut);   // 0x0000000141024780

// Hands the indexed value of a complete table on to the converter; when the table is missing, incomplete or the index is out of range, or the converter declines, clears the output instead.
// 0x0000000141022140
void sub_0000000141022140(Out_141024780* pOut, Table_141022140* pTable, void* pThird, void* pFourth, void* pFifth, unsigned int nIndex, void* pSeventh, void* pEighth)
{
    if (pTable && pTable->pFirst && pTable->pSecond && nIndex < pTable->nCount)
    {
        int nValue = pTable->pValues[nIndex];
        if (sub_0000000141029F80(pOut, pTable, pThird, pFourth, pFifth, nValue, pSeventh, pEighth, false))
            return;
    }
    sub_0000000141024780(pOut);
}
