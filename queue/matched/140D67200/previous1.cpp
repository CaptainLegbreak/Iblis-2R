// Written by port/gen3.py from the disassembly.

void sub_0000000140D66530(void* p1, void* p2);   // 0x0000000140D66530
extern void* g_0000000141F64C58;   // 0x0000000141F64C58
extern void* g_0000000141F64C48;   // 0x0000000141F64C48

// 0x0000000140D67200
void** sub_0000000140D67200(void* p1, void** pOut)
{
    sub_0000000140D66530(p1, pOut);
    pOut[0] = g_0000000141F64C58;
    pOut[1] = g_0000000141F64C48;
    return pOut;
}
