// Written by port/gen3.py from the disassembly.

void sub_00000001411D90F0(void* p1, void* p2);   // 0x00000001411D90F0
extern void* g_0000000141F66B48;   // 0x0000000141F66B48
extern void* g_0000000141F66B90;   // 0x0000000141F66B90

// 0x00000001411DAB70
void** sub_00000001411DAB70(void* p1, void** pOut)
{
    sub_00000001411D90F0(p1, pOut);
    pOut[0] = g_0000000141F66B48;
    pOut[1] = g_0000000141F66B90;
    return pOut;
}
