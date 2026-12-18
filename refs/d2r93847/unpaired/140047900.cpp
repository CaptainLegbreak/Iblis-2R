// Dynamic initializer (stands for the compiler's ??__E symbol): initialises the critical section 0x1434B3D88, clears the
// pointer 0x1434B3DB0 and the flag 0x1434B3DB8, and registers the destructor 0x141C89020 with atexit.

extern char g_00000001434B3D88[];   // 0x00000001434B3D88
extern void* g_00000001434B3DB0;   // 0x00000001434B3DB0
extern bool g_00000001434B3DB8;   // 0x00000001434B3DB8
bool sub_000000014122C580(void* pCriticalSection);   // 0x000000014122C580
void sub_0000000141C89020();   // 0x0000000141C89020
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x0000000140047900
void sub_0000000140047900()
{
    sub_000000014122C580(g_00000001434B3D88);
    g_00000001434B3DB0 = nullptr;
    g_00000001434B3DB8 = false;
    atexit(sub_0000000141C89020);
}
