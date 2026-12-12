// Written by port/gen3.py from the disassembly.

void sub_00000001411DE450(void* p1, void* p2);   // 0x00000001411DE450
extern void* g_0000000141F66D68;   // 0x0000000141F66D68
extern void* g_0000000141F66C20;   // 0x0000000141F66C20

// 0x00000001411EA3D0
void** sub_00000001411EA3D0(void* p1, void** pOut)
{
    sub_00000001411DE450(p1, pOut);
    pOut[0] = g_0000000141F66D68;
    pOut[1] = g_0000000141F66C20;
    return pOut;
}
