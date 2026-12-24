
#include <cstring>

struct Unit_1409177E0
{
    char pad_0000[0x6c];   // 0x00
    unsigned char nKind;   // 0x6c
};

struct Source_1409177E0
{
    char pad_0000[0x10];        // 0x00
    Unit_1409177E0* pFirst;     // 0x10
    Unit_1409177E0* pSecond;    // 0x18
    Unit_1409177E0* pThird;     // 0x20
};

struct Result_1409177E0
{
    int nCount;                 // 0x00
    unsigned char aKinds[8];    // 0x04
    unsigned char aOther[2];    // 0x0c
};

// 0x00000001409177E0
Result_1409177E0* sub_00000001409177E0(Source_1409177E0* pSource, Result_1409177E0* pResult)
{
    Unit_1409177E0* pSecond = pSource->pSecond;
    memset(pResult->aKinds, 0, sizeof(pResult->aKinds));
    memset(pResult->aOther, 0, sizeof(pResult->aOther));
    pResult->nCount = (pSecond != nullptr) + 1;
    pResult->aKinds[0] = pSource->pFirst->nKind;
    pResult->aOther[0] = pSource->pThird->nKind;
    if (pSecond)
        pResult->aKinds[1] = pSource->pSecond->nKind;
    return pResult;
}
