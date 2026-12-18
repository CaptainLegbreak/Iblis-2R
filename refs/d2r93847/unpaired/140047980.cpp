// Dynamic initializer (stands for the compiler's ??__E symbol): initialises the critical section 0x1434B3DC0, clears the
// pointer 0x1434B3DE8 and the flag 0x1434B3DF0, and registers the destructor 0x141C89080 with atexit.

extern char g_00000001434B3DC0[];   // 0x00000001434B3DC0
extern void* g_00000001434B3DE8;   // 0x00000001434B3DE8
extern bool g_00000001434B3DF0;   // 0x00000001434B3DF0
bool sub_000000014122C580(void* pCriticalSection);   // 0x000000014122C580
void sub_0000000141C89080();   // 0x0000000141C89080
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x0000000140047980
void sub_0000000140047980()
{
    sub_000000014122C580(g_00000001434B3DC0);
    g_00000001434B3DE8 = nullptr;
    g_00000001434B3DF0 = false;
    atexit(sub_0000000141C89080);
}
