struct D2Object140064CA0Strc
{
    char pad0x00[0xB8];
    unsigned char nPercent;             // 0xB8
    char pad0xB9[0xC0 - 0xB9];
    long long nCount;                   // 0xC0
};

void sub_0000000140069D50(D2Object140064CA0Strc* pObject);   // 0x0000000140069D50

// 0x0000000140064CA0
D2Object140064CA0Strc* sub_0000000140064CA0(D2Object140064CA0Strc* pObject)
{
    sub_0000000140069D50(pObject);
    pObject->nPercent = 100;
    pObject->nCount = 1;
    return pObject;
}
