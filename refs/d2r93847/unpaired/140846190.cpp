// D2R-only (widget UI): finds a top-level panel by the name 0x1400C7AA0 makes from the argument; 0 without a UI
// root (0x143440170). Written from the disassembly.

struct D2Global143440170Strc;

extern D2Global143440170Strc* g_0000000143440170;   // 0x0000000143440170
void* sub_00000001400C7AA0(void* pArg);   // 0x00000001400C7AA0
int sub_000000014089F760(D2Global143440170Strc* pBlock, void* pArg);   // 0x000000014089F760

// 0x0000000140846190
int sub_0000000140846190(void* pArg)
{
    if (g_0000000143440170)
    {
        void* pName = sub_00000001400C7AA0(pArg);
        return sub_000000014089F760(g_0000000143440170, pName);
    }

    return 0;
}
