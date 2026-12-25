// A global string's dynamic initializer: set it to its text, then register its destructor.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141533E50();   // 0x0000000141533E50
extern String_1400357E0 g_0000000141C2E778;   // 0x0000000141C2E778

// 0x0000000140048890
void sub_0000000140048890()
{
    sub_000000014005CDB0(&g_0000000141C2E778, "Lobby", 5);
    atexit(sub_0000000141533E50);
}
