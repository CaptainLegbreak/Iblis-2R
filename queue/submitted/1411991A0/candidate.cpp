// Written by port/gen3.py from the disassembly.

void sub_0000000141197120(void* p1, void* p2);   // 0x0000000141197120
extern void* g_0000000141F66558;   // 0x0000000141F66558
extern void* g_0000000141F66540;   // 0x0000000141F66540

// 0x00000001411991A0
void** sub_00000001411991A0(void* p1, void** pOut)
{
    sub_0000000141197120(p1, pOut);
    pOut[0] = g_0000000141F66558;
    pOut[1] = g_0000000141F66540;
    return pOut;
}
