struct D2Table1409E8640Strc
{
    char pad0x00[0x18];
    unsigned char* pValues;             // 0x18
};

// 0x00000001409E8640
int sub_00000001409E8640(D2Table1409E8640Strc* pTable, unsigned int nIndex)
{
    if (nIndex < 0x100)
    {
        return pTable->pValues[nIndex + 6];
    }

    return 0;
}
