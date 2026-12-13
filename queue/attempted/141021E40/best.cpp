struct Owner_141021E40;

struct Table_141021E40
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08
    unsigned int* pValues;                      // 0x10
    unsigned int nValues;                       // 0x18
};

bool sub_00000001410291C0(Owner_141021E40* pOwner, Table_141021E40* pTable, void* pArg3, void* pArg4, void* pArg5,
                          unsigned int nValue, void* pArg7, void* pArg8, bool bFlag);   // 0x00000001410291C0
void sub_0000000141022C80(Owner_141021E40* pOwner);   // 0x0000000141022C80

// Looks up the table's value at the index and hands everything on to 0x1410291C0; when the table or index is invalid,
// or that call fails, runs the owner's fallback.
// 0x0000000141021E40
void sub_0000000141021E40(Owner_141021E40* pOwner, Table_141021E40* pTable, void* pArg3, void* pArg4, void* pArg5,
                          unsigned int nIndex, void* pArg7, void* pArg8)
{
    if (pTable && pTable->pFirst && pTable->pSecond && nIndex < pTable->nValues)
    {
        if (sub_00000001410291C0(pOwner, pTable, pArg3, pArg4, pArg5, pTable->pValues[nIndex], pArg7, pArg8, false))
            return;
    }
    sub_0000000141022C80(pOwner);
}
