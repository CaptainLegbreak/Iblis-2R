// A global string's dynamic initializer: set it to its text, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141535550();   // 0x0000000141535550
extern String_1400357E0 g_0000000141C2EF58;   // 0x0000000141C2EF58

// 0x0000000140049470
void sub_0000000140049470()
{
    sub_000000014005CDB0(&g_0000000141C2EF58, "Lobby", 5);
    atexit(sub_0000000141535550);
}
