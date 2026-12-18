// Forwards to 0x14121F650 on the global instance 0x143562A60 when the subsystem is up (0x143562A58); -10 otherwise.
// Written from the disassembly.

extern bool g_0000000143562A58;   // 0x0000000143562A58
extern void* g_0000000143562A60;   // 0x0000000143562A60
int sub_000000014121F650(void* pInstance, void* pArg1, void* pArg2, int nArg3, int nArg4);   // 0x000000014121F650

// 0x000000014121CC60
int sub_000000014121CC60(void* pArg1, void* pArg2, int nArg3, int nArg4)
{
    if (!g_0000000143562A58)
    {
        return -10;
    }

    return sub_000000014121F650(g_0000000143562A60, pArg1, pArg2, nArg3, nArg4);
}
