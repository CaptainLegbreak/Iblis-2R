// Written by port/gen3.py from the disassembly.

void sub_0000000141272A10(void* p1, void* p2);   // 0x0000000141272A10
extern void* g_0000000141F67878;   // 0x0000000141F67878
extern void* g_0000000141F67868;   // 0x0000000141F67868

// 0x00000001412775A0
void** sub_00000001412775A0(void* p1, void** pOut)
{
    sub_0000000141272A10(p1, pOut);
    pOut[0] = g_0000000141F67878;
    pOut[1] = g_0000000141F67868;
    return pOut;
}
