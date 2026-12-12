struct D2Object140F59330Strc
{
    char pad0x00[0x58];
    int nType;                          // 0x58
    char pad0x5C[0x100 - 0x5C];
    int nMode;                          // 0x100
    char pad0x104[0x106 - 0x104];
    bool bFlag;                         // 0x106
};

// 0x0000000140F59330
int sub_0000000140F59330(D2Object140F59330Strc* pObject)
{
    if ((unsigned int)(pObject->nMode - 1) <= 1 || pObject->nType != 0x21)
    {
        return 2;
    }
    return pObject->bFlag == false;
}
