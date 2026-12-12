// Written by port/gen3.py from the disassembly.

void sub_0000000140D696D0(void* p1, void* p2);   // 0x0000000140D696D0
extern void* g_0000000141F64C88;   // 0x0000000141F64C88
extern void* g_0000000141F64CA8;   // 0x0000000141F64CA8

// 0x0000000140D6A060
void** sub_0000000140D6A060(void* p1, void** pOut)
{
    sub_0000000140D696D0(p1, pOut);
    pOut[0] = g_0000000141F64C88;
    pOut[1] = g_0000000141F64CA8;
    return pOut;
}
