struct Table_14101E2D0
{
    void* pFirst;
    void* pSecond;
    unsigned int* pIds;                     // 0x10
    unsigned int nIds;                      // 0x18
};

bool sub_0000000141023F10(void* pThis, Table_14101E2D0* pTable, void* pArg3, void* pArg4, bool bFlag, unsigned int nId, void* pArg6);   // 0x0000000141023F10
void sub_0000000141023EB0(void* pThis);   // 0x0000000141023EB0

// Runs the handler for the id at nIndex of a complete table; falls back to the default when it is missing or the handler fails.
// 0x000000014101E2D0
void sub_000000014101E2D0(void* pThis, Table_14101E2D0* pTable, void* pArg3, void* pArg4, unsigned int nIndex, void* pArg6)
{
    if (pTable && pTable->pFirst && pTable->pSecond && nIndex < pTable->nIds
        && sub_0000000141023F10(pThis, pTable, pArg3, pArg4, false, pTable->pIds[nIndex], pArg6))
        return;
    sub_0000000141023EB0(pThis);
}
