// A global string's dynamic initializer: set it to its text, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415353D0();   // 0x00000001415353D0
extern String_1400357E0 g_0000000141C2EE38;   // 0x0000000141C2EE38

// 0x00000001400493B0
void sub_00000001400493B0()
{
    sub_000000014005CDB0(&g_0000000141C2EE38, "Lobby", 5);
    atexit(sub_00000001415353D0);
}
