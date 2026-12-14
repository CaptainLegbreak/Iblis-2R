struct Value_1409AE5C0
{
    int nValue;                             // 0x00
    char aData[12];                         // 0x04
};
struct Entry_1409AE5C0
{
    unsigned int nKey;                      // 0x00
    Value_1409AE5C0 tValue;                 // 0x04
    char unk0x14[0x28 - 0x14];
};
struct Table_1409AE5C0
{
    char unk0x00[0x30];
    Entry_1409AE5C0* pEntries;              // 0x30
    unsigned int nCount;                    // 0x38
};

// 0x00000001409AE5C0
int sub_00000001409AE5C0(const Table_1409AE5C0* pTable, unsigned int nKey)
{
    const Entry_1409AE5C0* pFound = 0;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        if (nKey == pTable->pEntries[i].nKey)
        {
            pFound = &pTable->pEntries[i];
            break;
        }
    }
    Value_1409AE5C0 tValue = pFound ? pFound->tValue : Value_1409AE5C0();
    return tValue.nValue;
}
