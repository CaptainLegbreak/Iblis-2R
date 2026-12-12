struct Table_140ACEE10
{
    char pad0[0xC];
    int nCount;   // 0xC
};

unsigned short sub_0000000140ACE010(Table_140ACEE10* pTable);   // 0x0000000140ACE010
bool sub_0000000140AE52F0(Table_140ACEE10* pTable, int nIndex, unsigned short nKey);   // 0x0000000140AE52F0

struct Owner_140ACEE10
{
    void* pVtbl;               // 0x00
    Table_140ACEE10* pTable;   // 0x08
};

// 0x0000000140ACEE10
bool sub_0000000140ACEE10(Owner_140ACEE10* pOwner, int nIndex)
{
    Table_140ACEE10* pTable = pOwner->pTable;
    if (nIndex < pTable->nCount)
        return true;
    return sub_0000000140AE52F0(pTable, nIndex, sub_0000000140ACE010(pTable));
}
