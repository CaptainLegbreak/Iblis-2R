// Written by port/gen3.py from the disassembly.

void sub_000000014119B460(void* p1, void* p2);   // 0x000000014119B460
extern void* g_0000000141F66580;   // 0x0000000141F66580
extern void* g_0000000141F666A8;   // 0x0000000141F666A8

// 0x00000001411A3220
void** sub_00000001411A3220(void* p1, void** pOut)
{
    sub_000000014119B460(p1, pOut);
    pOut[0] = g_0000000141F66580;
    pOut[1] = g_0000000141F666A8;
    return pOut;
}
