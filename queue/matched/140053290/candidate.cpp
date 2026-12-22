// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D3E30();   // 0x00000001415D3E30
extern char g_0000000141E5AA30[];   // 0x0000000141E5AA30
extern const char g_000000014178B9C0[];   // 0x000000014178B9C0

// 0x0000000140053290
void sub_0000000140053290()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E5AA30, (const char*)g_000000014178B9C0, 10);
    atexit(sub_00000001415D3E30);
}
