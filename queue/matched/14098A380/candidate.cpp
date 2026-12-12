extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Unit_14098A380
{
    char pad_0000[0x6c];   // 0x00
    unsigned char nKind;   // 0x6c
};

struct Source_14098A380
{
    char pad_0000[0x10];        // 0x00
    Unit_14098A380* pFirst;     // 0x10
    Unit_14098A380* pSecond;    // 0x18
    Unit_14098A380* pThird;     // 0x20
};

struct Result_14098A380
{
    int nCount;                 // 0x00
    unsigned char aKinds[8];    // 0x04
    unsigned char aOther[2];    // 0x0c
};

// 0x000000014098A380
Result_14098A380* sub_000000014098A380(Source_14098A380* pSource, Result_14098A380* pResult)
{
    Unit_14098A380* pSecond = pSource->pSecond;
    memset(pResult->aKinds, 0, sizeof(pResult->aKinds));
    memset(pResult->aOther, 0, sizeof(pResult->aOther));
    pResult->nCount = (pSecond != nullptr) + 1;
    pResult->aKinds[0] = pSource->pFirst->nKind;
    pResult->aOther[0] = pSource->pThird->nKind;
    if (pSecond)
        pResult->aKinds[1] = pSource->pSecond->nKind;
    return pResult;
}
