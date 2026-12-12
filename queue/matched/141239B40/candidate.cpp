// Written by port/gen3.py from the disassembly.

void sub_0000000141236600(void* p1, void* p2);   // 0x0000000141236600
extern void* g_0000000141F67358;   // 0x0000000141F67358
extern void* g_0000000141F67360;   // 0x0000000141F67360

// 0x0000000141239B40
void** sub_0000000141239B40(void* p1, void** pOut)
{
    sub_0000000141236600(p1, pOut);
    pOut[0] = g_0000000141F67358;
    pOut[1] = g_0000000141F67360;
    return pOut;
}
