// Written by port/gen3.py from the disassembly.

void sub_0000000140D67620(void* p1, void* p2);   // 0x0000000140D67620
extern void* g_0000000141F64C68;   // 0x0000000141F64C68
extern void* g_0000000141F64C80;   // 0x0000000141F64C80

// 0x0000000140D68060
void** sub_0000000140D68060(void* p1, void** pOut)
{
    sub_0000000140D67620(p1, pOut);
    pOut[0] = g_0000000141F64C68;
    pOut[1] = g_0000000141F64C80;
    return pOut;
}
