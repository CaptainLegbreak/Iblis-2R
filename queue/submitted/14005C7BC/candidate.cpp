// Written by port/gen2.py from the disassembly.

void sub_000000014156F360(void* pObject);   // 0x000000014156F360
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415DBD40();   // 0x00000001415DBD40
extern char g_0000000141D66040[];   // 0x0000000141D66040

// 0x000000014005C7BC
void sub_000000014005C7BC()
{
    sub_000000014156F360(g_0000000141D66040);
    atexit(sub_00000001415DBD40);
}
