struct sub_0000000140B3C7C0_Self
{
    void* pVTable;                                   // +0x00
    void* pSource;                                   // +0x08
};

struct sub_0000000140B3C7C0_Result;

void sub_0000000140B3C0E0(sub_0000000140B3C7C0_Result* pResult, const int* pTable, void* pSource, void* pArg);   // 0x0000000140B3C0E0
extern const int g_0000000141DBDFE0[];   // 0x0000000141DBDFE0

// 0x0000000140B3C7C0
sub_0000000140B3C7C0_Result* sub_0000000140B3C7C0(sub_0000000140B3C7C0_Self* pSelf, sub_0000000140B3C7C0_Result* pResult, void* pArg)
{
    sub_0000000140B3C0E0(pResult, g_0000000141DBDFE0, pSelf->pSource, pArg);
    return pResult;
}
