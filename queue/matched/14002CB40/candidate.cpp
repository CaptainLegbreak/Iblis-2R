// A global string's dynamic initializer: set it to its text, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151EE40();   // 0x000000014151EE40
extern String_1400357E0 g_00000001418E5268;   // 0x00000001418E5268

// 0x000000014002CB40
void sub_000000014002CB40()
{
    sub_000000014005CDB0(&g_00000001418E5268, "Lobby", 5);
    atexit(sub_000000014151EE40);
}
