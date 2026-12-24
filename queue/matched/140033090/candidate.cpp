// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415239B0();   // 0x00000001415239B0
extern String_1400357E0 g_00000001418FDF38;   // 0x00000001418FDF38

// 0x0000000140033090
void sub_0000000140033090()
{
    sub_000000014005CDB0(&g_00000001418FDF38, "Lobby", 5);
    atexit(sub_00000001415239B0);
}
