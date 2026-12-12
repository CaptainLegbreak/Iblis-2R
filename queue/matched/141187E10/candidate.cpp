// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66378;   // 0x0000000141F66378
extern void* g_0000000141F66258;   // 0x0000000141F66258

// 0x0000000141187E10
void** sub_0000000141187E10(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66378;
    pOut[1] = g_0000000141F66258;
    return pOut;
}
