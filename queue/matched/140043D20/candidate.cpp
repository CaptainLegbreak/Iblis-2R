// Written by port/gen2.py from the disassembly.

#include <new>

struct Object_1407EE900
{
    Object_1407EE900();   // 0x00000001407EE900
};
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152EBA0();   // 0x000000014152EBA0
extern char g_0000000141D632B0[];   // 0x0000000141D632B0

// 0x0000000140043D20
void sub_0000000140043D20()
{
    new (g_0000000141D632B0) Object_1407EE900();
    atexit(sub_000000014152EBA0);
}
