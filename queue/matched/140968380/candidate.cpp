struct sub_0000000140968380_Table
{
    void* pFirst;
    void* pSecond;
    void (*pfnInvoke)(sub_0000000140968380_Table* pTable, void* pOwner);
};

// 0x0000000140968380
void sub_0000000140968380(sub_0000000140968380_Table** ppTable)
{
    sub_0000000140968380_Table* pTable = *ppTable;
    pTable->pfnInvoke(pTable, ppTable);
}
