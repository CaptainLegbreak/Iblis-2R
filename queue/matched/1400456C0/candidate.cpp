extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

extern char g_0000000141C2D418[]; // 0x0000000141C2D418
extern unsigned long long g_0000000141C2D420; // 0x0000000141C2D420
void sub_000000014152F9D0(); // 0x000000014152F9D0

// 0x00000001400456C0
int sub_00000001400456C0()
{
    g_0000000141C2D420 = reinterpret_cast<unsigned long long>(g_0000000141C2D418) | 1;
    return atexit(sub_000000014152F9D0);
}
