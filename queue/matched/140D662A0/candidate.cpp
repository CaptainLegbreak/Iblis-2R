// Written by port/gen3.py from the disassembly.

void sub_0000000140D653C0(void* p1, void* p2);   // 0x0000000140D653C0
extern void* g_0000000141F64C40;   // 0x0000000141F64C40
extern void* g_0000000141F64C30;   // 0x0000000141F64C30

// 0x0000000140D662A0
void** sub_0000000140D662A0(void* p1, void** pOut)
{
    sub_0000000140D653C0(p1, pOut);
    pOut[0] = g_0000000141F64C40;
    pOut[1] = g_0000000141F64C30;
    return pOut;
}
