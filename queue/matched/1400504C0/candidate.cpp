// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CF560();   // 0x00000001415CF560
extern char g_0000000141E59270[];   // 0x0000000141E59270
extern const char g_0000000141720F6C[];   // 0x0000000141720F6C

// 0x00000001400504C0
void sub_00000001400504C0()
{
    sub_000000014005CDA0(g_0000000141E59270, g_0000000141720F6C, 5);
    atexit(sub_00000001415CF560);
}
