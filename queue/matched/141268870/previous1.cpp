// Written by port/gen3.py from the disassembly.

void sub_0000000141266C90(void* p1, void* p2);   // 0x0000000141266C90
extern void* g_0000000141F677A0;   // 0x0000000141F677A0
extern void* g_0000000141F677B0;   // 0x0000000141F677B0

// 0x0000000141268870
void** sub_0000000141268870(void* p1, void** pOut)
{
    sub_0000000141266C90(p1, pOut);
    pOut[0] = g_0000000141F677A0;
    pOut[1] = g_0000000141F677B0;
    return pOut;
}
