// Written by port/gen3.py from the disassembly.

void sub_000000014120CD70(void* p1, void* p2);   // 0x000000014120CD70
extern void* g_0000000141F66FF0;   // 0x0000000141F66FF0
extern void* g_0000000141F66FF8;   // 0x0000000141F66FF8

// 0x0000000141210350
void** sub_0000000141210350(void* p1, void** pOut)
{
    sub_000000014120CD70(p1, pOut);
    pOut[0] = g_0000000141F66FF0;
    pOut[1] = g_0000000141F66FF8;
    return pOut;
}
