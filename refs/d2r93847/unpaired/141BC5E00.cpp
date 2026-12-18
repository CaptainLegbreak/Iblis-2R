struct sub_0000000141BC5E00_Result
{
    char _unk0x00[0x20];
    int nState;                                      // +0x20
};

void sub_0000000141BC5930(sub_0000000141BC5E00_Result* pResult, void* pSource);   // 0x0000000141BC5930

// 0x0000000141BC5E00
sub_0000000141BC5E00_Result* sub_0000000141BC5E00(void* pSource, sub_0000000141BC5E00_Result* pResult)
{
    sub_0000000141BC5930(pResult, pSource);
    pResult->nState = 1;
    return pResult;
}
