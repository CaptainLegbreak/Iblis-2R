struct D2Object140F58EF0Strc
{
    char pad0x00[0x58];
    int nType;                          // 0x58
};

// 0x0000000140F58EF0
int sub_0000000140F58EF0(D2Object140F58EF0Strc* pObject)
{
    long long nType = pObject->nType;
    if ((unsigned long long)nType > 0x22) return 2;
    if ((1ll << nType) & 0x618000002ll) return 0;
    return 2;
}
