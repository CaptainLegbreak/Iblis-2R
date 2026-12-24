struct sub_000000014038FDD0_Entry
{
    int nType;
    char _04[0x8];
    int nId;
};

// 0x000000014038FDD0
int sub_000000014038FDD0(void* pUnused, sub_000000014038FDD0_Entry* pEntry)
{
    int nResult = 1;
    if (!pEntry)
        return 0;
    if (pEntry->nType == nResult)
    {
        if (!pEntry->nId || pEntry->nId == 12)
            nResult = 0;
    }
    else if (pEntry->nType == 0)
    {
        if (!pEntry->nId || pEntry->nId == 17)
            nResult = 0;
    }
    else
        nResult = 0;
    return nResult;
}
