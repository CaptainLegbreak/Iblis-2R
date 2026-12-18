// D2R-only: an exit-time cleanup: releases the global object and clears it. Written from the disassembly.

extern void* g_0000000143BF6BB8;   // 0x0000000143BF6BB8

void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

// 0x0000000141CAC410
void sub_0000000141CAC410()
{
    if (g_0000000143BF6BB8)
    {
        sub_0000000140A3BEB0(g_0000000143BF6BB8, 0, 0);
        g_0000000143BF6BB8 = nullptr;
    }
}
