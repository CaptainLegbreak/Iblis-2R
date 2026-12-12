// Written by port/gen3.py from the disassembly.

void sub_000000014125EF40(void* p1, void* p2);   // 0x000000014125EF40
extern void* g_0000000141F67730;   // 0x0000000141F67730
extern void* g_0000000141F676F0;   // 0x0000000141F676F0

// 0x00000001412608B0
void** sub_00000001412608B0(void* p1, void** pOut)
{
    sub_000000014125EF40(p1, pOut);
    pOut[0] = g_0000000141F67730;
    pOut[1] = g_0000000141F676F0;
    return pOut;
}
