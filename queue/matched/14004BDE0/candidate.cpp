// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C8190();   // 0x00000001415C8190
extern char g_0000000141E56A70[];   // 0x0000000141E56A70
extern const char g_0000000141720F6C[];   // 0x0000000141720F6C

// 0x000000014004BDE0
void sub_000000014004BDE0()
{
    sub_000000014005CDA0(g_0000000141E56A70, g_0000000141720F6C, 5);
    atexit(sub_00000001415C8190);
}
