// Written by port/gen3.py from the disassembly.

void sub_00000001411FEC50(void* p1, void* p2);   // 0x00000001411FEC50
extern void* g_0000000141F66EC0;   // 0x0000000141F66EC0
extern void* g_0000000141F66EC8;   // 0x0000000141F66EC8

// 0x00000001411FFEE0
void** sub_00000001411FFEE0(void* p1, void** pOut)
{
    sub_00000001411FEC50(p1, pOut);
    pOut[0] = g_0000000141F66EC0;
    pOut[1] = g_0000000141F66EC8;
    return pOut;
}
