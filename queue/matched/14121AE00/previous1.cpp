// Written by port/gen3.py from the disassembly.

void sub_000000014120CD70(void* p1, void* p2);   // 0x000000014120CD70
extern void* g_0000000141F67018;   // 0x0000000141F67018
extern void* g_0000000141F66FB0;   // 0x0000000141F66FB0

// 0x000000014121AE00
void** sub_000000014121AE00(void* p1, void** pOut)
{
    sub_000000014120CD70(p1, pOut);
    pOut[0] = g_0000000141F67018;
    pOut[1] = g_0000000141F66FB0;
    return pOut;
}
