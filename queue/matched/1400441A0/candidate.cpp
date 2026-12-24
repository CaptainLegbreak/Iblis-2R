// Written by port/gen2.py from the disassembly.

#include <new>

struct Object_1407EE900
{
    Object_1407EE900();   // 0x00000001407EE900
};
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152EE40();   // 0x000000014152EE40
extern char g_0000000141D63590[];   // 0x0000000141D63590

// 0x00000001400441A0
void sub_00000001400441A0()
{
    new (g_0000000141D63590) Object_1407EE900();
    atexit(sub_000000014152EE40);
}
