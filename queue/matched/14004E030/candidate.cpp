// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CB530();   // 0x00000001415CB530
extern char g_0000000141E57C18[];   // 0x0000000141E57C18
extern const char g_0000000141720F6C[];   // 0x0000000141720F6C

// 0x000000014004E030
void sub_000000014004E030()
{
    sub_000000014005CDA0(g_0000000141E57C18, g_0000000141720F6C, 5);
    atexit(sub_00000001415CB530);
}
