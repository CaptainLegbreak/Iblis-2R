// Written by port/gen3.py from the disassembly.

void sub_00000001412ADF60(void* p1, void* p2);   // 0x00000001412ADF60
extern void* g_0000000141F67D88;   // 0x0000000141F67D88
extern void* g_0000000141F67D80;   // 0x0000000141F67D80

// 0x00000001412AECC0
void** sub_00000001412AECC0(void* p1, void** pOut)
{
    sub_00000001412ADF60(p1, pOut);
    pOut[0] = g_0000000141F67D88;
    pOut[1] = g_0000000141F67D80;
    return pOut;
}
