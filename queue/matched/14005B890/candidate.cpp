// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154CCC0();   // 0x000000014154CCC0
extern String_1400357E0 g_0000000141DCE728;   // 0x0000000141DCE728

// 0x000000014005B890
void sub_000000014005B890()
{
    sub_000000014005CDB0(&g_0000000141DCE728, "public_default", 14);
    atexit(sub_000000014154CCC0);
}
