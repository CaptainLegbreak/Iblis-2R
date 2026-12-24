// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141545B80();   // 0x0000000141545B80
extern char g_0000000141D6B868[];   // 0x0000000141D6B868

// 0x00000001400534B0
void sub_00000001400534B0()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D6B868, "whisper_chat", 12);
    atexit(sub_0000000141545B80);
}
