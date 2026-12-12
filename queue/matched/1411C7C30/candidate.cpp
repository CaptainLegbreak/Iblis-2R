// Written by port/gen3.py from the disassembly.

void sub_00000001411C6820(void* p1, void* p2);   // 0x00000001411C6820
extern void* g_0000000141F669B8;   // 0x0000000141F669B8
extern void* g_0000000141F669A8;   // 0x0000000141F669A8

// 0x00000001411C7C30
void** sub_00000001411C7C30(void* p1, void** pOut)
{
    sub_00000001411C6820(p1, pOut);
    pOut[0] = g_0000000141F669B8;
    pOut[1] = g_0000000141F669A8;
    return pOut;
}
