// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153DB70();   // 0x000000014153DB70
extern char g_0000000141D68D98[];   // 0x0000000141D68D98

// 0x000000014004E760
void sub_000000014004E760()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D68D98, "public_custom", 13);
    atexit(sub_000000014153DB70);
}
