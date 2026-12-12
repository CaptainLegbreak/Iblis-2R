// Written by port/gen3.py from the disassembly.

void sub_0000000141296610(void* p1, void* p2);   // 0x0000000141296610
extern void* g_0000000141F67B98;   // 0x0000000141F67B98
extern void* g_0000000141F67BA0;   // 0x0000000141F67BA0

// 0x0000000141296D40
void** sub_0000000141296D40(void* p1, void** pOut)
{
    sub_0000000141296610(p1, pOut);
    pOut[0] = g_0000000141F67B98;
    pOut[1] = g_0000000141F67BA0;
    return pOut;
}
