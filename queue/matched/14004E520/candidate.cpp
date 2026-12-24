// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014153D770();   // 0x000000014153D770
extern char g_0000000141D68B40[];   // 0x0000000141D68B40

// 0x000000014004E520
void sub_000000014004E520()
{
    sub_000000014005CDB0((String_1400357E0*)g_0000000141D68B40, "world_chat", 10);
    atexit(sub_000000014153D770);
}
