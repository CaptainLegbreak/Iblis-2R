// A global string's dynamic initializer: set it empty, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415336E0();   // 0x00000001415336E0
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern String_1400357E0 g_0000000141D65A80;   // 0x0000000141D65A80
// iblis: differs another unit sees only its bytes; this is the string object that the initializer constructs

// 0x00000001400484F0
void sub_00000001400484F0()
{
    sub_000000014005CDB0(&g_0000000141D65A80, g_0000000141568C30, 0);
    atexit(sub_00000001415336E0);
}
