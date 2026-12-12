// The import is a 32-bit millisecond tick: other call sites compare it unsigned against a stored tick + 600.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

// 0x000000014007E730
void sub_000000014007E730();

// 0x0000000141D6829C
extern int g_0000000141D6829C;
// 0x0000000141D68288
extern int g_0000000141D68288;
// 0x0000000141D682B8
extern unsigned long g_0000000141D682B8;
// 0x0000000141EC1682
extern unsigned char g_0000000141EC1682;
// 0x0000000141EC1684
extern unsigned short g_0000000141EC1684;

// 0x00000001400FA190
void sub_00000001400FA190()
{
    g_0000000141D6829C = 1;
    g_0000000141D68288 = 0;
    sub_000000014007E730();
    g_0000000141D682B8 = GetTickCount();
    g_0000000141EC1682 = 0;
    g_0000000141EC1684 = 0;
}
