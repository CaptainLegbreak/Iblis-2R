// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C8CB0();   // 0x00000001415C8CB0
extern char g_0000000141E56EA8[];   // 0x0000000141E56EA8
extern const char g_0000000141717700[];   // 0x0000000141717700

// 0x000000014004C440
void sub_000000014004C440()
{
    sub_000000014005CDA0(g_0000000141E56EA8, g_0000000141717700, 4);
    atexit(sub_00000001415C8CB0);
}
