struct sub_0000000140AA73E0_Self
{
    char _unk0x00[0x8];
    int nFirst;                                      // +0x08
    int nSecond;                                     // +0x0C
};

void sub_0000000140AA70E0(sub_0000000140AA73E0_Self* pSelf, void* pResult, int nFirst, int nSecond, bool bFlag);   // 0x0000000140AA70E0

// 0x0000000140AA73E0
void* sub_0000000140AA73E0(sub_0000000140AA73E0_Self* pSelf, void* pResult, bool bFlag)
{
    sub_0000000140AA70E0(pSelf, pResult, pSelf->nFirst, pSelf->nSecond, bFlag);
    return pResult;
}
