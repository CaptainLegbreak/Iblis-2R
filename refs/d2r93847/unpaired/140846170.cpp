// Runs 0x14089F760 on the block the global 0x143440170 points to (tail call), or returns 0 when there is none.

struct D2Global143440170Strc;

extern D2Global143440170Strc* g_0000000143440170;   // 0x0000000143440170
int sub_000000014089F760(D2Global143440170Strc* pBlock, void* pArg);   // 0x000000014089F760

// 0x0000000140846170
int sub_0000000140846170(void* pArg)
{
    if (g_0000000143440170)
    {
        return sub_000000014089F760(g_0000000143440170, pArg);
    }
    return 0;
}
