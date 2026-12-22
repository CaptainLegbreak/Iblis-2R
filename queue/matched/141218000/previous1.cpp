// Written by port/gen3.py from the disassembly.

void sub_000000014120CD70(void* p1, void* p2);   // 0x000000014120CD70
extern void* g_0000000141F66FC0;   // 0x0000000141F66FC0
extern void* g_0000000141F670F8;   // 0x0000000141F670F8

// 0x0000000141218000
void** sub_0000000141218000(void* p1, void** pOut)
{
    sub_000000014120CD70(p1, pOut);
    pOut[0] = g_0000000141F66FC0;
    pOut[1] = g_0000000141F670F8;
    return pOut;
}
