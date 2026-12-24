// A global string's dynamic initializer: set it to its text, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014151F000();   // 0x000000014151F000
extern String_1400357E0 g_00000001418E53A8;   // 0x00000001418E53A8

// 0x000000014002CC80
void sub_000000014002CC80()
{
    sub_000000014005CDB0(&g_00000001418E53A8, "Game Chat", 9);
    atexit(sub_000000014151F000);
}
