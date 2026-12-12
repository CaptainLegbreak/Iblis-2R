// Clears a thread-local flag at TLS offset 0x11F0, after the on-demand TLS initialiser guard (byte at TLS+0x1C).
struct sub_000000014005A540_ThreadState
{
    bool bFlag;
};

extern thread_local bool g_bThreadFlag;   // 0x00000001400011F0

// 0x000000014005A540
void sub_000000014005A540()
{
    g_bThreadFlag = false;
}
