typedef long (*Function_141538F40)(void* pArg1, void* pArg2, void* pArg3, void* pArg4);

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258
extern void* g_0000000141D3AA90;   // 0x0000000141D3AA90

// Forwards to the dynamically loaded entry point, or fails when it was not found.
// 0x0000000141538F40
long sub_0000000141538F40(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    Function_141538F40 pfnTarget = (Function_141538F40)g_0000000141D3AA90;
    if (!pfnTarget)
        return 0xBAD00007;
    g_00000001415DD258((void*)pfnTarget);
    return pfnTarget(pArg1, pArg2, pArg3, pArg4);
}
