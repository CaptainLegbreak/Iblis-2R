// Written by port/gen3.py from the disassembly.

void sub_0000000140D6C410(void* p1, void* p2);   // 0x0000000140D6C410
extern void* g_0000000141F64CD0;   // 0x0000000141F64CD0
extern void* g_0000000141F64CC8;   // 0x0000000141F64CC8

// 0x0000000140D6D200
void** sub_0000000140D6D200(void* p1, void** pOut)
{
    sub_0000000140D6C410(p1, pOut);
    pOut[0] = g_0000000141F64CD0;
    pOut[1] = g_0000000141F64CC8;
    return pOut;
}
