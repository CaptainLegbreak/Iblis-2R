// Ported by tools/clone_port.py from the verified 0x00000001407EC470 (sub_00000001407EC470): the same code once relocations are masked.
typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the verified definition takes one parameter; this caller passes rdx=0 for the unused second slot

extern void* g_0000000141EBB150;   // 0x0000000141EBB150
// iblis: differs used as the pointer it holds; the other unit only takes its address as char[]

// 0x00000001415D82D0
void sub_00000001415D82D0()
{
    if (!g_0000000141EBB150)
        return;
    if (g_0000000141DE7278)
    {
        g_0000000141DE7278(g_0000000141EBB150, 0);
    }
    else
    {
        sub_00000001407E3030(g_0000000141EBB150, 0);
    }
    g_0000000141EBB150 = nullptr;
}
