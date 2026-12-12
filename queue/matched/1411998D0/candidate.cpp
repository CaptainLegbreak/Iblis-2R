// Written by port/gen3.py from the disassembly.

void sub_0000000141197120(void* p1, void* p2);   // 0x0000000141197120
extern void* g_0000000141F66530;   // 0x0000000141F66530
extern void* g_0000000141F66538;   // 0x0000000141F66538

// 0x00000001411998D0
void** sub_00000001411998D0(void* p1, void** pOut)
{
    sub_0000000141197120(p1, pOut);
    pOut[0] = g_0000000141F66530;
    pOut[1] = g_0000000141F66538;
    return pOut;
}
