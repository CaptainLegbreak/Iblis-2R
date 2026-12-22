// Written by port/gen2.py from the disassembly.

#include <new>

struct Object_14085FB50
{
    Object_14085FB50();   // 0x000000014085FB50
};
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BB3D0();   // 0x00000001415BB3D0
extern char g_000000014208D4B0[];   // 0x000000014208D4B0

// 0x00000001400404D0
void sub_00000001400404D0()
{
    new (g_000000014208D4B0) Object_14085FB50();
    atexit(sub_00000001415BB3D0);
}
