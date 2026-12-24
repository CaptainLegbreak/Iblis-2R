// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141523B10();   // 0x0000000141523B10
extern String_1400357E0 g_00000001418FDFC8;   // 0x00000001418FDFC8

// 0x00000001400330F0
void sub_00000001400330F0()
{
    sub_000000014005CDB0(&g_00000001418FDFC8, "Game Chat", 9);
    atexit(sub_0000000141523B10);
}
