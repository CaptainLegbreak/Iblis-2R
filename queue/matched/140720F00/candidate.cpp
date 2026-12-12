// Written by port/gen3.py from the disassembly.

void sub_000000014071FF70(void* p1, void* p2);   // 0x000000014071FF70
extern void* g_0000000141EF8250;   // 0x0000000141EF8250
extern void* g_0000000141EF8240;   // 0x0000000141EF8240

// 0x0000000140720F00
void** sub_0000000140720F00(void* p1, void** pOut)
{
    sub_000000014071FF70(p1, pOut);
    pOut[0] = g_0000000141EF8250;
    pOut[1] = g_0000000141EF8240;
    return pOut;
}
