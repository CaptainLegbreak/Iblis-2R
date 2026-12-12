// Written by port/gen3.py from the disassembly.

void sub_000000014120CD70(void* p1, void* p2);   // 0x000000014120CD70
extern void* g_0000000141F67050;   // 0x0000000141F67050
extern void* g_0000000141F67048;   // 0x0000000141F67048

// 0x0000000141215CA0
void** sub_0000000141215CA0(void* p1, void** pOut)
{
    sub_000000014120CD70(p1, pOut);
    pOut[0] = g_0000000141F67050;
    pOut[1] = g_0000000141F67048;
    return pOut;
}
