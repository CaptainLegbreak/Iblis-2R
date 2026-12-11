// Written by port/gen3.py from the disassembly.

void sub_00000001412ADF60(void* p1, void* p2);   // 0x00000001412ADF60
extern void* g_0000000141F67D90;   // 0x0000000141F67D90
extern void* g_0000000141F67D98;   // 0x0000000141F67D98

// 0x00000001412AF330
void** sub_00000001412AF330(void* p1, void** pOut)
{
    sub_00000001412ADF60(p1, pOut);
    pOut[0] = g_0000000141F67D90;
    pOut[1] = g_0000000141F67D98;
    return pOut;
}
