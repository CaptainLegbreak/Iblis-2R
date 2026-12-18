// D2R-only: an exit-time cleanup: releases the global buffer when it owns its storage and clears the pointer.
// Written from the disassembly.

extern void* g_00000001435461C0;   // 0x00000001435461C0
extern long long g_00000001435461D0;   // 0x00000001435461D0

void sub_0000000140F6F0C0(void* pData);   // 0x0000000140F6F0C0

// 0x0000000141C8EB60
void sub_0000000141C8EB60()
{
    if (g_00000001435461D0 >= 0)
    {
        sub_0000000140F6F0C0(g_00000001435461C0);
        g_00000001435461C0 = nullptr;
    }
}
