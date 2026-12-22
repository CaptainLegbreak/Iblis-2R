// Written by port/gen2.py from the disassembly.

#include <new>

struct Object_14085FB50
{
    Object_14085FB50();   // 0x000000014085FB50
};
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BD350();   // 0x00000001415BD350
extern char g_0000000141E52540[];   // 0x0000000141E52540

// 0x0000000140043DF0
void sub_0000000140043DF0()
{
    new (g_0000000141E52540) Object_14085FB50();
    atexit(sub_00000001415BD350);
}
