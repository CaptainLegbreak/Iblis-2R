// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D3ED0();   // 0x00000001415D3ED0
extern char g_0000000141E5AB48[];   // 0x0000000141E5AB48
extern const char g_0000000141717700[];   // 0x0000000141717700

// 0x00000001400532F0
void sub_00000001400532F0()
{
    sub_000000014005CDA0(g_0000000141E5AB48, g_0000000141717700, 4);
    atexit(sub_00000001415D3ED0);
}
