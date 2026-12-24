struct Value_14093B970
{
    int nValue;                             // 0x00
    char aData[12];                         // 0x04
};
struct Entry_14093B970
{
    unsigned int nKey;                      // 0x00
    Value_14093B970 tValue;                 // 0x04
    char unk0x14[0x28 - 0x14];
};
struct Table_14093B970
{
    char unk0x00[0x30];
    Entry_14093B970* pEntries;              // 0x30
    unsigned int nCount;                    // 0x38
};

// 0x000000014093B970
int sub_000000014093B970(const Table_14093B970* pTable, unsigned int nKey)
{
    const Entry_14093B970* pFound = 0;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        if (nKey == pTable->pEntries[i].nKey)
        {
            pFound = &pTable->pEntries[i];
            break;
        }
    }
    Value_14093B970 tValue = pFound ? pFound->tValue : Value_14093B970();
    return tValue.nValue;
}
