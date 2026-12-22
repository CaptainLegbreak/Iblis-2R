// Written by port/gen3.py from the disassembly.

void sub_00000001411DE450(void* p1, void* p2);   // 0x00000001411DE450
extern void* g_0000000141F66DB0;   // 0x0000000141F66DB0
extern void* g_0000000141F66C38;   // 0x0000000141F66C38

// 0x00000001411F5D40
void** sub_00000001411F5D40(void* p1, void** pOut)
{
    sub_00000001411DE450(p1, pOut);
    pOut[0] = g_0000000141F66DB0;
    pOut[1] = g_0000000141F66C38;
    return pOut;
}
