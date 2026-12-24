// The import is a 32-bit millisecond tick: other call sites compare it unsigned against a stored tick + 600.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

// 0x00000001400729B0
void sub_00000001400729B0();

// 0x0000000141C79078
extern int g_0000000141C79078;
// 0x0000000141C79064
extern int g_0000000141C79064;
// 0x0000000141C7907C
extern unsigned long g_0000000141C7907C;
// 0x0000000141DD23AA
extern unsigned char g_0000000141DD23AA;
// 0x0000000141DD23AC
extern unsigned short g_0000000141DD23AC;

// 0x00000001400DE2A0
void sub_00000001400DE2A0()
{
    g_0000000141C79078 = 1;
    g_0000000141C79064 = 0;
    sub_00000001400729B0();
    g_0000000141C7907C = GetTickCount();
    g_0000000141DD23AA = 0;
    g_0000000141DD23AC = 0;
}
