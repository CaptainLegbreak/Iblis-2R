// Written by port/gen2.py from the disassembly.

void sub_000000014085FB50(void* pObject);   // 0x000000014085FB50
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BD330();   // 0x00000001415BD330
extern char g_0000000141E52290[];   // 0x0000000141E52290

// 0x0000000140043DB0
void sub_0000000140043DB0()
{
    sub_000000014085FB50(g_0000000141E52290);
    atexit(sub_00000001415BD330);
}
