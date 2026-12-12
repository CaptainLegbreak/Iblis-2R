// Written by port/gen3.py from the disassembly.

void sub_0000000141173000(void* p1, void* p2);   // 0x0000000141173000
extern void* g_0000000141F66370;   // 0x0000000141F66370
extern void* g_0000000141F66358;   // 0x0000000141F66358

// 0x000000014118ABC0
void** sub_000000014118ABC0(void* p1, void** pOut)
{
    sub_0000000141173000(p1, pOut);
    pOut[0] = g_0000000141F66370;
    pOut[1] = g_0000000141F66358;
    return pOut;
}
