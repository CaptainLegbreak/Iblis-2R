// Written by port/gen2.py from the disassembly.

#include <new>

struct Settings_1405D99C0
{
    Settings_1405D99C0();   // 0x00000001405D99C0
};
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141527940();   // 0x0000000141527940
extern char g_0000000141D39CA0[];   // 0x0000000141D39CA0

// 0x0000000140038470
void sub_0000000140038470()
{
    new (g_0000000141D39CA0) Settings_1405D99C0();
    atexit(sub_0000000141527940);
}
