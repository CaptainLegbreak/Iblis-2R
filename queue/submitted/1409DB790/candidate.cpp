struct D2Table1409DB790Strc
{
    char pad0x00[0x18];
    unsigned short* pValues;            // 0x18
};

// 0x00000001409DB790
unsigned short sub_00000001409DB790(D2Table1409DB790Strc* pTable, unsigned int nIndex)
{
    if (nIndex < 0x100)
    {
        return pTable->pValues[nIndex];
    }

    return 0;
}
