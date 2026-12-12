struct sub_00000001410D2570_Entry
{
    int nPacked;
    float fValue;
};

// 0x00000001410D2570
void sub_00000001410D2570(sub_00000001410D2570_Entry* pEntry, int nValue, float fValue, int nFlag)
{
    pEntry->fValue = fValue;
    pEntry->nPacked = (nValue * 2) | nFlag;
}
