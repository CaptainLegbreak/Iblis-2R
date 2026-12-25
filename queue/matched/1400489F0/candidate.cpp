// A global string's dynamic initializer: set it to its text, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415340B0();   // 0x00000001415340B0
extern String_1400357E0 g_0000000141D65B70;   // 0x0000000141D65B70
// iblis: differs another unit sees only its bytes; this is the string object that the initializer constructs

// 0x00000001400489F0
void sub_00000001400489F0()
{
    sub_000000014005CDB0(&g_0000000141D65B70, "party", 5);
    atexit(sub_00000001415340B0);
}
