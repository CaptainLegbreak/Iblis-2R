// 0x00000001414AA830  lane 2r-djd1
// Forwards to the dynamically resolved entry point at g_141C4B888 through the Control Flow Guard check, or fails
// with 0xBAD00007 when it was never resolved.
typedef int (*Entry_00000001414AA830)(void* pArg1, unsigned int nArg2, void* pArg3, void* pArg4);
extern Entry_00000001414AA830 g_0000000141C4B888;   // 0x0000000141C4B888

typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

// 0x00000001414AA830
int sub_00000001414AA830(void* pArg1, unsigned int nArg2, void* pArg3, void* pArg4)
{
    Entry_00000001414AA830 pfnEntry = g_0000000141C4B888;
    if (!pfnEntry)
        return (int)0xBAD00007;
    g_000000014154F220((void*)pfnEntry);
    return pfnEntry(pArg1, nArg2, pArg3, pArg4);
}
