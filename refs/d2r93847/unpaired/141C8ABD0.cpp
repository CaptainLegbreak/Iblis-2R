// D2R-only: an exit-time cleanup: releases the global object and clears it. Written from the disassembly.

extern void* g_00000001434CECF8;   // 0x00000001434CECF8

void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

// 0x0000000141C8ABD0
void sub_0000000141C8ABD0()
{
    if (g_00000001434CECF8)
    {
        sub_0000000140A3BEB0(g_00000001434CECF8, 0, 0);
        g_00000001434CECF8 = nullptr;
    }
}
