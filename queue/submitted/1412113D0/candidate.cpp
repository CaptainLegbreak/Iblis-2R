// Written by port/gen3.py from the disassembly.

void sub_000000014120CD70(void* p1, void* p2);   // 0x000000014120CD70
extern void* g_0000000141F67040;   // 0x0000000141F67040
extern void* g_0000000141F67128;   // 0x0000000141F67128

// 0x00000001412113D0
void** sub_00000001412113D0(void* p1, void** pOut)
{
    sub_000000014120CD70(p1, pOut);
    pOut[0] = g_0000000141F67040;
    pOut[1] = g_0000000141F67128;
    return pOut;
}
