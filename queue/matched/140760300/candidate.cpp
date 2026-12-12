// Written by port/gen3.py from the disassembly.

void sub_000000014075D7B0(void* p1, void* p2);   // 0x000000014075D7B0
extern void* g_0000000141EF8678;   // 0x0000000141EF8678
extern void* g_0000000141EF8670;   // 0x0000000141EF8670

// 0x0000000140760300
void** sub_0000000140760300(void* p1, void** pOut)
{
    sub_000000014075D7B0(p1, pOut);
    pOut[0] = g_0000000141EF8678;
    pOut[1] = g_0000000141EF8670;
    return pOut;
}
