// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D4230();   // 0x00000001415D4230
extern char g_0000000141E5AC88[];   // 0x0000000141E5AC88
extern const char g_000000014178B9D0[];   // 0x000000014178B9D0

// 0x00000001400534D0
void sub_00000001400534D0()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E5AC88, (const char*)g_000000014178B9D0, 13);
    atexit(sub_00000001415D4230);
}
