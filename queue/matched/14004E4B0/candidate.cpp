// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CBD30();   // 0x00000001415CBD30
extern char g_0000000141E57FD8[];   // 0x0000000141E57FD8
extern const char g_000000014178B9A0[];   // 0x000000014178B9A0

// 0x000000014004E4B0
void sub_000000014004E4B0()
{
    sub_000000014005CDA0(g_0000000141E57FD8, g_000000014178B9A0, 14);
    atexit(sub_00000001415CBD30);
}
