struct sub_000000014104E2A0_Entry
{
    int nPacked;
    float fValue;
};

// 0x000000014104E2A0
void sub_000000014104E2A0(sub_000000014104E2A0_Entry* pEntry, int nValue, float fValue, int nFlag)
{
    pEntry->fValue = fValue;
    pEntry->nPacked = (nValue * 2) | nFlag;
}
