// Written by port/gen3.py from the disassembly.

void sub_0000000141226970(void* p1, void* p2);   // 0x0000000141226970
extern void* g_0000000141F67240;   // 0x0000000141F67240
extern void* g_0000000141F67258;   // 0x0000000141F67258

// 0x00000001412280D0
void** sub_00000001412280D0(void* p1, void** pOut)
{
    sub_0000000141226970(p1, pOut);
    pOut[0] = g_0000000141F67240;
    pOut[1] = g_0000000141F67258;
    return pOut;
}
