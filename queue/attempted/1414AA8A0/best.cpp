typedef long (*Function_00000001414AA8A0)(void* pArg);
typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220
extern void* g_0000000141C4B850;   // 0x0000000141C4B850
extern Function_00000001414AA8A0 g_0000000141C4B8B0;   // 0x0000000141C4B8B0

// Calls an entry point loaded at run time: fails with 0xBAD00007 when the module is not loaded and 0xBAD0000C when
// the entry point is missing.
// 0x00000001414AA8A0
long sub_00000001414AA8A0(void* pArg)
{
    if (!g_0000000141C4B850)
        return (long)0xBAD00007UL;
    Function_00000001414AA8A0 pFunction = g_0000000141C4B8B0;
    if (!pFunction)
        return (long)0xBAD0000CUL;
    g_000000014154F220((void*)pFunction);
    return pFunction(pArg);
}
