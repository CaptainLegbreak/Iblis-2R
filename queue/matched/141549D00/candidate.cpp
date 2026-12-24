// Ported by tools/clone_port.py from the verified 0x000000014077B350 (sub_000000014077B350): the same code once relocations are masked.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the verified definition takes one parameter; this caller passes rdx=0 for the unused second slot

extern void* g_0000000141DCC178;   // 0x0000000141DCC178
// iblis: differs used as the pointer it holds; the other unit only takes its address as char[]

// 0x0000000141549D00
void sub_0000000141549D00()
{
    if (!g_0000000141DCC178)
        return;
    if (g_0000000141CF8068)
    {
        g_0000000141CF8068(g_0000000141DCC178, 0);
    }
    else
    {
        sub_0000000140771F10(g_0000000141DCC178, 0);
    }
    g_0000000141DCC178 = nullptr;
}
