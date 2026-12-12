// Written by port/gen3.py from the disassembly.

void sub_00000001412A4370(void* p1, void* p2);   // 0x00000001412A4370
extern void* g_0000000141F67CD0;   // 0x0000000141F67CD0
extern void* g_0000000141F67CC0;   // 0x0000000141F67CC0

// 0x00000001412A5820
void** sub_00000001412A5820(void* p1, void** pOut)
{
    sub_00000001412A4370(p1, pOut);
    pOut[0] = g_0000000141F67CD0;
    pOut[1] = g_0000000141F67CC0;
    return pOut;
}
