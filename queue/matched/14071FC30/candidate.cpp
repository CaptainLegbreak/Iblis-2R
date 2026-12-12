// Written by port/gen3.py from the disassembly.

void sub_000000014071EF70(void* p1, void* p2);   // 0x000000014071EF70
extern void* g_0000000141EF8238;   // 0x0000000141EF8238
extern void* g_0000000141EF8230;   // 0x0000000141EF8230

// 0x000000014071FC30
void** sub_000000014071FC30(void* p1, void** pOut)
{
    sub_000000014071EF70(p1, pOut);
    pOut[0] = g_0000000141EF8238;
    pOut[1] = g_0000000141EF8230;
    return pOut;
}
