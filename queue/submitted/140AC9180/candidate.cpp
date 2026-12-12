struct sub_0000000140AC9180Strc
{
    char pad0[0x108];
    int nValue;
    char pad10C[0x13C - 0x10C];
    int nOverride;
};

// 0x0000000140AC9180
void sub_0000000140AC9180(sub_0000000140AC9180Strc* p, int nValue, int* pResult)
{
    if (*pResult > 0)
        return;

    if (p->nOverride > 0)
    {
        *pResult = p->nOverride;
        return;
    }

    if (nValue < 0)
    {
        *pResult = 1;
        return;
    }

    p->nValue = nValue;
}
