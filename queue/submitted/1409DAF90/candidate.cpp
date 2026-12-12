struct sub_00000001409DAF90_Table
{
    void* pFirst;
    void* pSecond;
    void (*pfnInvoke)(sub_00000001409DAF90_Table* pTable, void* pOwner);
};

// 0x00000001409DAF90
void sub_00000001409DAF90(sub_00000001409DAF90_Table** ppTable)
{
    sub_00000001409DAF90_Table* pTable = *ppTable;
    pTable->pfnInvoke(pTable, ppTable);
}
