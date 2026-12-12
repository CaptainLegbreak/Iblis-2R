// Written by port/gen3.py from the disassembly.

void sub_0000000140755F30(void* p1, void* p2);   // 0x0000000140755F30
extern void* g_0000000141EF85D8;   // 0x0000000141EF85D8
extern void* g_0000000141EF85E0;   // 0x0000000141EF85E0

// 0x0000000140756EB0
void** sub_0000000140756EB0(void* p1, void** pOut)
{
    sub_0000000140755F30(p1, pOut);
    pOut[0] = g_0000000141EF85D8;
    pOut[1] = g_0000000141EF85E0;
    return pOut;
}
