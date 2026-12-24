typedef long (*Function_1414AA900)(void* pArg1, void* pArg2, void* pArg3, void* pArg4);

typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220
extern void* g_0000000141C4B890;   // 0x0000000141C4B890

// Forwards to the dynamically loaded entry point, or fails when it was not found.
// 0x00000001414AA900
long sub_00000001414AA900(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    Function_1414AA900 pfnTarget = (Function_1414AA900)g_0000000141C4B890;
    if (!pfnTarget)
        return 0xBAD00007;
    g_000000014154F220((void*)pfnTarget);
    return pfnTarget(pArg1, pArg2, pArg3, pArg4);
}
