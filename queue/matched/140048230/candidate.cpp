// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C18D0();   // 0x00000001415C18D0
extern char g_0000000141E549F0[];   // 0x0000000141E549F0
extern const char g_0000000141720F6C[];   // 0x0000000141720F6C

// 0x0000000140048230
void sub_0000000140048230()
{
    sub_000000014005CDA0(g_0000000141E549F0, g_0000000141720F6C, 5);
    atexit(sub_00000001415C18D0);
}
