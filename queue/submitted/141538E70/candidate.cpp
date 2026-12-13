// 0x0000000141538E70  lane 2r-djd1
// Forwards to the dynamically resolved entry point at g_141D3AA88 through the Control Flow Guard check, or fails
// with 0xBAD00007 when it was never resolved.
typedef int (*Entry_0000000141538E70)(void* pArg1, unsigned int nArg2, void* pArg3, void* pArg4);
extern Entry_0000000141538E70 g_0000000141D3AA88;   // 0x0000000141D3AA88

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

// 0x0000000141538E70
int sub_0000000141538E70(void* pArg1, unsigned int nArg2, void* pArg3, void* pArg4)
{
    Entry_0000000141538E70 pfnEntry = g_0000000141D3AA88;
    if (!pfnEntry)
        return (int)0xBAD00007;
    g_00000001415DD258((void*)pfnEntry);
    return pfnEntry(pArg1, nArg2, pArg3, pArg4);
}
