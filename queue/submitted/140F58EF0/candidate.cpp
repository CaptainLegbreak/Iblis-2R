struct D2Object140F58EF0Strc
{
    char pad0x00[0x58];
    int nType;                          // 0x58
};

// 0x0000000140F58EF0
int sub_0000000140F58EF0(D2Object140F58EF0Strc* pObject)
{
    int nType = pObject->nType;
    if (nType == 1 || nType == 27 || nType == 28 || nType == 33 || nType == 34)
        return 0;
    return 2;
}
