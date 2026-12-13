// 0x0000000140FEF700  looks up an entry by index: its value and whether its second field is zero

struct sub_0000000140FEF700_Result
{
    int nValue;     // 0x00
    bool bZero;     // 0x04
};

struct sub_0000000140FEF700_Entry
{
    int nValue;         // 0x00
    int nFlag;          // 0x04
    long long nUnused;  // 0x08
};

struct sub_0000000140FEF700_Table
{
    char pad00[0x38];
    sub_0000000140FEF700_Entry* pEntries;   // 0x38
    unsigned int nCount;                    // 0x40

    sub_0000000140FEF700_Result Get(unsigned int nIndex) const;
};

// 0x0000000140FEF700
sub_0000000140FEF700_Result sub_0000000140FEF700_Table::Get(unsigned int nIndex) const
{
    sub_0000000140FEF700_Result tResult;
    tResult.nValue = 0;
    tResult.bZero = false;
    if (nIndex < nCount)
    {
        tResult.nValue = pEntries[nIndex].nValue;
        tResult.bZero = pEntries[nIndex].nFlag == 0;
    }
    return tResult;
}
