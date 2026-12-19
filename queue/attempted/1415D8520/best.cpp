// Ported by tools/clone_port.py from the verified 0x00000001407EC470 (sub_00000001407EC470): the same code once relocations are masked.
typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

extern void* g_0000000141EBB618;   // 0x0000000141EBB618

// 0x00000001415D8520
void sub_00000001415D8520()
{
    if (g_0000000141EBB618)
    {
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(g_0000000141EBB618, 0);
        }
        else
        {
            sub_00000001407E3030(g_0000000141EBB618, 0);
        }
    }
    g_0000000141EBB618 = nullptr;
}
