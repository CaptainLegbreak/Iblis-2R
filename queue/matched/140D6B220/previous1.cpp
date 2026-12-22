// Written by port/gen3.py from the disassembly.

void sub_0000000140D696D0(void* p1, void* p2);   // 0x0000000140D696D0
extern void* g_0000000141F64C90;   // 0x0000000141F64C90
extern void* g_0000000141F64CA0;   // 0x0000000141F64CA0

// 0x0000000140D6B220
void** sub_0000000140D6B220(void* p1, void** pOut)
{
    sub_0000000140D696D0(p1, pOut);
    pOut[0] = g_0000000141F64C90;
    pOut[1] = g_0000000141F64CA0;
    return pOut;
}
