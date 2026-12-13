struct Owner_141021EC0;

struct Table_141021EC0
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08
    unsigned int* pValues;                      // 0x10
    unsigned int nValues;                       // 0x18
};

bool sub_0000000141029430(Owner_141021EC0* pOwner, Table_141021EC0* pTable, void* pArg3, void* pArg4, void* pArg5,
                          unsigned int nValue, void* pArg7, void* pArg8, bool bFlag);   // 0x0000000141029430
void sub_00000001410230B0(Owner_141021EC0* pOwner);   // 0x00000001410230B0

// Looks up the table's value at the index and hands everything on to 0x141029430; when the table or index is invalid,
// or that call fails, runs the owner's fallback.
// 0x0000000141021EC0
void sub_0000000141021EC0(Owner_141021EC0* pOwner, Table_141021EC0* pTable, void* pArg3, void* pArg4, void* pArg5,
                          unsigned int nIndex, void* pArg7, void* pArg8)
{
    if (pTable && pTable->pFirst && pTable->pSecond && nIndex < pTable->nValues)
    {
        if (sub_0000000141029430(pOwner, pTable, pArg3, pArg4, pArg5, pTable->pValues[nIndex], pArg7, pArg8, false))
            return;
    }
    sub_00000001410230B0(pOwner);
}
