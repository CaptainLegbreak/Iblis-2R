struct D2Object14005FDA0Strc
{
    char pad0x00[0xB8];
    unsigned char nPercent;             // 0xB8
    char pad0xB9[0xC0 - 0xB9];
    long long nCount;                   // 0xC0
};

void String_140064800(D2Object14005FDA0Strc* pObject);   // 0x0000000140064800

// 0x000000014005FDA0
D2Object14005FDA0Strc* sub_000000014005FDA0(D2Object14005FDA0Strc* pObject)
{
    String_140064800(pObject);
    pObject->nPercent = 100;
    pObject->nCount = 1;
    return pObject;
}
