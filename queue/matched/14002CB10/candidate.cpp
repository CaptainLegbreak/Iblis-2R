// A global string's dynamic initializer: set it to its text, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151EE00();   // 0x000000014151EE00
extern String_1400357E0 g_00000001418E52C8;   // 0x00000001418E52C8

// 0x000000014002CB10
void sub_000000014002CB10()
{
    sub_000000014005CDB0(&g_00000001418E52C8, "Trade", 5);
    atexit(sub_000000014151EE00);
}
