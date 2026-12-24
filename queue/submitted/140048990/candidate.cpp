// A global string's dynamic initializer: set it to its text, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141534010();   // 0x0000000141534010
extern String_1400357E0 g_0000000141D65B98;   // 0x0000000141D65B98
// iblis: differs another unit sees only its bytes; this is the string object that the initializer constructs

// 0x0000000140048990
void sub_0000000140048990()
{
    sub_000000014005CDB0(&g_0000000141D65B98, "public_custom", 13);
    atexit(sub_0000000141534010);
}
