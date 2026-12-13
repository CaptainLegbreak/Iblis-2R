typedef long (*Function_0000000141538EE0)(void* pArg);
typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258
extern void* g_0000000141D3AA50;   // 0x0000000141D3AA50
extern Function_0000000141538EE0 g_0000000141D3AAB0;   // 0x0000000141D3AAB0

// Calls an entry point loaded at run time: fails with 0xBAD00007 when the module is not loaded and 0xBAD0000C when
// the entry point is missing.
// 0x0000000141538EE0
long sub_0000000141538EE0(void* pArg)
{
    if (!g_0000000141D3AA50)
        return (long)0xBAD00007UL;
    Function_0000000141538EE0 pFunction = g_0000000141D3AAB0;
    if (!pFunction)
        return (long)0xBAD0000CUL;
    g_00000001415DD258((void*)pFunction);
    return pFunction(pArg);
}
