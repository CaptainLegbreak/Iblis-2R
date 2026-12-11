// Written by port/gen3.py from the disassembly.

void sub_0000000140D67620(void* p1, void* p2);   // 0x0000000140D67620
extern void* g_0000000141F64C78;   // 0x0000000141F64C78
extern void* g_0000000141F64C60;   // 0x0000000141F64C60

// 0x0000000140D692D0
void** sub_0000000140D692D0(void* p1, void** pOut)
{
    sub_0000000140D67620(p1, pOut);
    pOut[0] = g_0000000141F64C78;
    pOut[1] = g_0000000141F64C60;
    return pOut;
}
