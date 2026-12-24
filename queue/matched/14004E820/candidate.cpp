// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153DCB0();   // 0x000000014153DCB0
extern char g_0000000141D68D48[];   // 0x0000000141D68D48

// 0x000000014004E820
void sub_000000014004E820()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D68D48, "whisper_chat", 12);
    atexit(sub_000000014153DCB0);
}
