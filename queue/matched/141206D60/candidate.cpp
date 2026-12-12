// Written by port/gen3.py from the disassembly.

void sub_0000000141206020(void* p1, void* p2);   // 0x0000000141206020
extern void* g_0000000141F66F68;   // 0x0000000141F66F68
extern void* g_0000000141F66F70;   // 0x0000000141F66F70

// 0x0000000141206D60
void** sub_0000000141206D60(void* p1, void** pOut)
{
    sub_0000000141206020(p1, pOut);
    pOut[0] = g_0000000141F66F68;
    pOut[1] = g_0000000141F66F70;
    return pOut;
}
