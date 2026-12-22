// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BFBA0();   // 0x00000001415BFBA0
extern char g_0000000141E54040[];   // 0x0000000141E54040
extern const char g_0000000141717700[];   // 0x0000000141717700

// 0x00000001400471C0
void sub_00000001400471C0()
{
    sub_000000014005CDA0(g_0000000141E54040, g_0000000141717700, 4);
    atexit(sub_00000001415BFBA0);
}
