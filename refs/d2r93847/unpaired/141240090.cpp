// When 0x14123EFC0 succeeds on the lock 0x143576110: whether 0x143576180 is set, and the counter 0x143576118 is
// decremented. Written from the disassembly.

extern unsigned char g_0000000143576110[];   // 0x0000000143576110
extern int g_0000000143576118;   // 0x0000000143576118
extern void* g_0000000143576180;   // 0x0000000143576180
int sub_000000014123EFC0(void* pLock);   // 0x000000014123EFC0
// 0x0000000141240090
int sub_0000000141240090()
{
    int nResult = 0;
    if (sub_000000014123EFC0(g_0000000143576110))
    {
        nResult = g_0000000143576180 != nullptr;
        --g_0000000143576118;
    }

    return nResult;
}
