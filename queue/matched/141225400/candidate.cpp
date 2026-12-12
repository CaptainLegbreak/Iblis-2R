// Written by port/gen3.py from the disassembly.

void sub_0000000141223850(void* p1, void* p2);   // 0x0000000141223850
extern void* g_0000000141F67200;   // 0x0000000141F67200
extern void* g_0000000141F67228;   // 0x0000000141F67228

// 0x0000000141225400
void** sub_0000000141225400(void* p1, void** pOut)
{
    sub_0000000141223850(p1, pOut);
    pOut[0] = g_0000000141F67200;
    pOut[1] = g_0000000141F67228;
    return pOut;
}
