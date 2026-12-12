// Written by port/gen3.py from the disassembly.

void sub_00000001411D90F0(void* p1, void* p2);   // 0x00000001411D90F0
extern void* g_0000000141F66B88;   // 0x0000000141F66B88
extern void* g_0000000141F66B78;   // 0x0000000141F66B78

// 0x00000001411DBB70
void** sub_00000001411DBB70(void* p1, void** pOut)
{
    sub_00000001411D90F0(p1, pOut);
    pOut[0] = g_0000000141F66B88;
    pOut[1] = g_0000000141F66B78;
    return pOut;
}
