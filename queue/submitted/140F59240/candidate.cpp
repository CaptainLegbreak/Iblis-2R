struct D2Object140F59240Strc
{
    char pad0x00[0x58];
    int nType;                          // 0x58
    char pad0x5C[0x100 - 0x5C];
    int nMode;                          // 0x100
    char pad0x104[0x105 - 0x104];
    bool bFlag;                         // 0x105
};

// 0x0000000140F59240
int sub_0000000140F59240(D2Object140F59240Strc* pObject)
{
    if ((unsigned int)(pObject->nMode - 1) <= 1 || pObject->nType != 0x1B)
    {
        return 2;
    }
    return pObject->bFlag == false;
}
