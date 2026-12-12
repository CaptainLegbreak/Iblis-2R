// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415CD190();   // 0x00000001415CD190
extern char g_0000000141E58758[];   // 0x0000000141E58758
extern const char g_000000014178B980[];   // 0x000000014178B980

// 0x000000014004F050
void sub_000000014004F050()
{
    sub_000000014005CDA0(g_0000000141E58758, g_000000014178B980, 9);
    atexit(sub_00000001415CD190);
}
