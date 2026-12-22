// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BE9C0();   // 0x00000001415BE9C0
extern char g_0000000141E53B10[];   // 0x0000000141E53B10
extern const char g_000000014178B980[];   // 0x000000014178B980

// 0x0000000140046230
void sub_0000000140046230()
{
    sub_000000014005CDA0(g_0000000141E53B10, g_000000014178B980, 9);
    atexit(sub_00000001415BE9C0);
}
