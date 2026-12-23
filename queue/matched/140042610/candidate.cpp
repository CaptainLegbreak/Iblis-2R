// Written by port/gen2.py from the disassembly.

#include <new>

struct Object_14085FB50
{
    Object_14085FB50();   // 0x000000014085FB50
};
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BC7F0();   // 0x00000001415BC7F0
struct Element_14085FB10;
extern Element_14085FB10 g_0000000141E50510;   // 0x0000000141E50510

// 0x0000000140042610
void sub_0000000140042610()
{
    new (&g_0000000141E50510) Object_14085FB50();
    atexit(sub_00000001415BC7F0);
}
