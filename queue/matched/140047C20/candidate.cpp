// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141532770();   // 0x0000000141532770
extern char g_0000000141D652B0[];   // 0x0000000141D652B0

// 0x0000000140047C20
void sub_0000000140047C20()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D652B0, "whisper_chat", 12);
    atexit(sub_0000000141532770);
}
