extern "C" void* __cdecl _create_locale(int category, const char* locale);

extern const char g_000000014172B448[]; // 0x000000014172B448
extern void* g_0000000141E2AEE8; // 0x0000000141E2AEE8

// 0x000000014003F7D0
void sub_000000014003F7D0()
{
    g_0000000141E2AEE8 = _create_locale(0, g_000000014172B448);
}
