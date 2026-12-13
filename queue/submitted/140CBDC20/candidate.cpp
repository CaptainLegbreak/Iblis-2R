void sub_00000001406B1890(void* pOwner, int nIndex, void* pArg1, void* pArg2);   // 0x00000001406B1890

struct Record_140CBDC20
{
    unsigned short nUnknown00;
    unsigned short nId;              // 0x02
    unsigned char aUnknown04[0x1E4];
};

struct Table_140CBDC20
{
    unsigned char aUnknown00[0x1A8];
    void* pOwner;                    // 0x1A8
    unsigned char aUnknown1B0[0x58];
    Record_140CBDC20* pRecords;      // 0x208
    unsigned long long nCount;       // 0x210
};

// Finds the record with the id and, when found, passes its index to the owner.
// 0x0000000140CBDC20
void sub_0000000140CBDC20(Table_140CBDC20* pTable, void* pUnused, unsigned int nId)
{
    int i = 0;
    for (; (unsigned long long)i < pTable->nCount; ++i)
    {
        if (pTable->pRecords[i].nId == nId)
            break;
    }
    if ((unsigned long long)i != pTable->nCount)
        sub_00000001406B1890(pTable->pOwner, i, nullptr, nullptr);
}
