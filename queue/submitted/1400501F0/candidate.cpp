// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CF070();   // 0x00000001415CF070
extern char g_0000000141E590B8[];   // 0x0000000141E590B8
extern const char g_0000000141720F6C[];   // 0x0000000141720F6C

// 0x00000001400501F0
void sub_00000001400501F0()
{
    sub_000000014005CDA0(g_0000000141E590B8, g_0000000141720F6C, 5);
    atexit(sub_00000001415CF070);
}
