// Written by port/gen2.py from the disassembly.

#include <new>

struct Settings_140649370
{
    Settings_140649370();   // 0x0000000140649370
};
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B60C0();   // 0x00000001415B60C0
extern char g_0000000141E28F20[];   // 0x0000000141E28F20

// 0x0000000140038520
void sub_0000000140038520()
{
    new (g_0000000141E28F20) Settings_140649370();
    atexit(sub_00000001415B60C0);
}
