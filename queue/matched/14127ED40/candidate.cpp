// Written by port/gen3.py from the disassembly.

void sub_000000014127C1E0(void* p1, void* p2);   // 0x000000014127C1E0
extern void* g_0000000141F67980;   // 0x0000000141F67980
extern void* g_0000000141F67958;   // 0x0000000141F67958

// 0x000000014127ED40
void** sub_000000014127ED40(void* p1, void** pOut)
{
    sub_000000014127C1E0(p1, pOut);
    pOut[0] = g_0000000141F67980;
    pOut[1] = g_0000000141F67958;
    return pOut;
}
