// Written by port/gen3.py from the disassembly.

void sub_000000014120CD70(void* p1, void* p2);   // 0x000000014120CD70
extern void* g_0000000141F67038;   // 0x0000000141F67038
extern void* g_0000000141F66FC8;   // 0x0000000141F66FC8

// 0x000000014120F110
void** sub_000000014120F110(void* p1, void** pOut)
{
    sub_000000014120CD70(p1, pOut);
    pOut[0] = g_0000000141F67038;
    pOut[1] = g_0000000141F66FC8;
    return pOut;
}
