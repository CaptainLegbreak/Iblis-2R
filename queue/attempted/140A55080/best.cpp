struct Table_140A55080
{
    char pad0[0xC];
    int nCount;   // 0xC
};

unsigned short sub_0000000140A54280(Table_140A55080* pTable);   // 0x0000000140A54280
bool sub_0000000140A6B560(Table_140A55080* pTable, int nIndex, unsigned short nKey);   // 0x0000000140A6B560

struct Owner_140A55080
{
    void* pVtbl;               // 0x00
    Table_140A55080* pTable;   // 0x08
};

// 0x0000000140A55080
bool sub_0000000140A55080(Owner_140A55080* pOwner, int nIndex)
{
    Table_140A55080* pTable = pOwner->pTable;
    if (nIndex < pTable->nCount)
        return true;
    return sub_0000000140A6B560(pTable, nIndex, sub_0000000140A54280(pTable));
}
