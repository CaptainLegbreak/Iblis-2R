// Written by port/gen2.py from the disassembly.

#include <new>

struct Object_1407EE900
{
    Object_1407EE900();   // 0x00000001407EE900
};
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152CB20();   // 0x000000014152CB20
extern char g_0000000141D5F530[];   // 0x0000000141D5F530

// 0x00000001400402E0
void sub_00000001400402E0()
{
    new (g_0000000141D5F530) Object_1407EE900();
    atexit(sub_000000014152CB20);
}
