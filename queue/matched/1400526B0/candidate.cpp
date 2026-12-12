// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D3130();   // 0x00000001415D3130
extern char g_0000000141E5A788[];   // 0x0000000141E5A788
extern const char g_000000014178B970[];   // 0x000000014178B970

// 0x00000001400526B0
void sub_00000001400526B0()
{
    sub_000000014005CDA0(g_0000000141E5A788, g_000000014178B970, 10);
    atexit(sub_00000001415D3130);
}
