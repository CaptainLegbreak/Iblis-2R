// Written by port/gen3.py from the disassembly.

void sub_000000014128EA00(void* p1, void* p2);   // 0x000000014128EA00
extern void* g_0000000141F67B80;   // 0x0000000141F67B80
extern void* g_0000000141F67B08;   // 0x0000000141F67B08

// 0x0000000141293760
void** sub_0000000141293760(void* p1, void** pOut)
{
    sub_000000014128EA00(p1, pOut);
    pOut[0] = g_0000000141F67B80;
    pOut[1] = g_0000000141F67B08;
    return pOut;
}
