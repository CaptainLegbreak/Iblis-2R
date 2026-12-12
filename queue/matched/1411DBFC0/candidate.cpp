// Written by port/gen3.py from the disassembly.

void sub_00000001411D90F0(void* p1, void* p2);   // 0x00000001411D90F0
extern void* g_0000000141F66B80;   // 0x0000000141F66B80
extern void* g_0000000141F66BA8;   // 0x0000000141F66BA8

// 0x00000001411DBFC0
void** sub_00000001411DBFC0(void* p1, void** pOut)
{
    sub_00000001411D90F0(p1, pOut);
    pOut[0] = g_0000000141F66B80;
    pOut[1] = g_0000000141F66BA8;
    return pOut;
}
