// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C46F0();   // 0x00000001415C46F0
extern char g_0000000141E556B0[];   // 0x0000000141E556B0
extern const char g_000000014178B990[];   // 0x000000014178B990

// 0x0000000140049AA0
void sub_0000000140049AA0()
{
    sub_000000014005CDA0(g_0000000141E556B0, g_000000014178B990, 11);
    atexit(sub_00000001415C46F0);
}
