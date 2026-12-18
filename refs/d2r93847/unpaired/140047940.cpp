// Dynamic initializer (stands for the compiler's ??__E symbol): initialises the critical section 0x1434B3D50, clears the
// pointer 0x1434B3D78 and the flag 0x1434B3D80, and registers the destructor 0x141C89050 with atexit.

extern char g_00000001434B3D50[];   // 0x00000001434B3D50
extern void* g_00000001434B3D78;   // 0x00000001434B3D78
extern bool g_00000001434B3D80;   // 0x00000001434B3D80
bool sub_000000014122C580(void* pCriticalSection);   // 0x000000014122C580
void sub_0000000141C89050();   // 0x0000000141C89050
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x0000000140047940
void sub_0000000140047940()
{
    sub_000000014122C580(g_00000001434B3D50);
    g_00000001434B3D78 = nullptr;
    g_00000001434B3D80 = false;
    atexit(sub_0000000141C89050);
}
