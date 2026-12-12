// Written by port/gen3.py from the disassembly.

void sub_0000000141258000(void* p1, void* p2);   // 0x0000000141258000
extern void* g_0000000141F676B0;   // 0x0000000141F676B0
extern void* g_0000000141F676B8;   // 0x0000000141F676B8

// 0x0000000141259170
void** sub_0000000141259170(void* p1, void** pOut)
{
    sub_0000000141258000(p1, pOut);
    pOut[0] = g_0000000141F676B0;
    pOut[1] = g_0000000141F676B8;
    return pOut;
}
