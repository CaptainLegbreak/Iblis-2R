// A global string's dynamic initializer: set it empty, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141534790();   // 0x0000000141534790
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern String_1400357E0 g_0000000141D65E40;   // 0x0000000141D65E40
// iblis: differs another unit sees only its bytes; this is the string object that the initializer constructs

// 0x0000000140048D80
void sub_0000000140048D80()
{
    sub_000000014005CDB0(&g_0000000141D65E40, g_0000000141568C30, 0);
    atexit(sub_0000000141534790);
}
