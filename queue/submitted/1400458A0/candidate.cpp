// Written by port/gen2.py from the disassembly.

void sub_0000000141548234(void* pObject);   // 0x0000000141548234
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BE330();   // 0x00000001415BE330
extern char g_0000000141E538C0[];   // 0x0000000141E538C0

// 0x00000001400458A0
void sub_00000001400458A0()
{
    sub_0000000141548234(g_0000000141E538C0);
    atexit(sub_00000001415BE330);
}
