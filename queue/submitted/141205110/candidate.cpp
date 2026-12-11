// Written by port/gen3.py from the disassembly.

void sub_0000000141202990(void* p1, void* p2);   // 0x0000000141202990
extern void* g_0000000141F66F40;   // 0x0000000141F66F40
extern void* g_0000000141F66F30;   // 0x0000000141F66F30

// 0x0000000141205110
void** sub_0000000141205110(void* p1, void** pOut)
{
    sub_0000000141202990(p1, pOut);
    pOut[0] = g_0000000141F66F40;
    pOut[1] = g_0000000141F66F30;
    return pOut;
}
