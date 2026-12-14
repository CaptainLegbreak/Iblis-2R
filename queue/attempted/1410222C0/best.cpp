struct Table_1410222C0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    const int* pValues;                     // 0x10
    unsigned int nCount;                    // 0x18
};
struct Buf1410230B0;
bool sub_0000000141029430(Buf1410230B0* pOut, Table_1410222C0* pTable, void* pThird, void* pFourth, void* pFifth, int nValue, void* pSeventh, void* pEighth, bool bFlag);   // 0x0000000141029430
void sub_00000001410230B0(Buf1410230B0* pOut);   // 0x00000001410230B0

// Hands the indexed value of a complete table on to the converter; when the table is missing, incomplete or the index is out of range, or the converter declines, clears the output instead.
// 0x00000001410222C0
void sub_00000001410222C0(Buf1410230B0* pOut, Table_1410222C0* pTable, void* pThird, void* pFourth, void* pFifth, unsigned int nIndex, void* pSeventh, void* pEighth)
{
    if (pTable && pTable->pFirst && pTable->pSecond && nIndex < pTable->nCount)
    {
        int nValue = pTable->pValues[nIndex];
        if (sub_0000000141029430(pOut, pTable, pThird, pFourth, pFifth, nValue, pSeventh, pEighth, true))
            return;
    }
    sub_00000001410230B0(pOut);
}
