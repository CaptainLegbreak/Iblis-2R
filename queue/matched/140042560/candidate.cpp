// Written by port/gen2.py from the disassembly.

#include <new>

struct Object_1407EE900
{
    Object_1407EE900();   // 0x00000001407EE900
};
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152E050();   // 0x000000014152E050
struct Element_1407EE8C0;
extern Element_1407EE8C0 g_0000000141D61260;   // 0x0000000141D61260

// 0x0000000140042560
void sub_0000000140042560()
{
    new (&g_0000000141D61260) Object_1407EE900();
    atexit(sub_000000014152E050);
}
