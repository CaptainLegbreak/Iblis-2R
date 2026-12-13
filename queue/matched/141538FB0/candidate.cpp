// 0x0000000141538FB0  forwards to 0x1415388F0 with the global instance, or fails when there is none

extern void* g_0000000141D3AA90;   // 0x0000000141D3AA90

int sub_00000001415388F0(void* pInstance, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x00000001415388F0

// 0x0000000141538FB0
int sub_0000000141538FB0(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    if (!g_0000000141D3AA90)
        return (int)0xBAD00007;
    return sub_00000001415388F0(g_0000000141D3AA90, pArg1, pArg2, pArg3, pArg4);
}
