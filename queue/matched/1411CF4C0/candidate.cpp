// Written by port/gen3.py from the disassembly.

void sub_00000001411C9580(void* p1, void* p2);   // 0x00000001411C9580
extern void* g_0000000141F66A18;   // 0x0000000141F66A18
extern void* g_0000000141F66A60;   // 0x0000000141F66A60

// 0x00000001411CF4C0
void** sub_00000001411CF4C0(void* p1, void** pOut)
{
    sub_00000001411C9580(p1, pOut);
    pOut[0] = g_0000000141F66A18;
    pOut[1] = g_0000000141F66A60;
    return pOut;
}
