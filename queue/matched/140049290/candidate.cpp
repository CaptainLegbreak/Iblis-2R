// A global string's dynamic initializer: set it to its text, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415351D0();   // 0x00000001415351D0
extern String_1400357E0 g_0000000141C2EC88;   // 0x0000000141C2EC88

// 0x0000000140049290
void sub_0000000140049290()
{
    sub_000000014005CDB0(&g_0000000141C2EC88, "Game Chat", 9);
    atexit(sub_00000001415351D0);
}
