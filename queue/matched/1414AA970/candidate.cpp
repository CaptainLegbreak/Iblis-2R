// 0x00000001414AA970  forwards to 0x1414AA2B0 with the global instance, or fails when there is none

extern void* g_0000000141C4B890;   // 0x0000000141C4B890

int sub_00000001414AA2B0(void* pInstance, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x00000001414AA2B0

// 0x00000001414AA970
int sub_00000001414AA970(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    if (!g_0000000141C4B890)
        return (int)0xBAD00007;
    return sub_00000001414AA2B0(g_0000000141C4B890, pArg1, pArg2, pArg3, pArg4);
}
