// Written by port/gen3.py from the disassembly.

void sub_0000000141223850(void* p1, void* p2);   // 0x0000000141223850
extern void* g_0000000141F67210;   // 0x0000000141F67210
extern void* g_0000000141F67208;   // 0x0000000141F67208

// 0x0000000141224E40
void** sub_0000000141224E40(void* p1, void** pOut)
{
    sub_0000000141223850(p1, pOut);
    pOut[0] = g_0000000141F67210;
    pOut[1] = g_0000000141F67208;
    return pOut;
}
