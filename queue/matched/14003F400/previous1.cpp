extern "C" void* __cdecl _create_locale(int category, const char* locale);

extern const char g_000000014172B448[]; // 0x000000014172B448
extern void* g_0000000141E2A1F0; // 0x0000000141E2A1F0

// 0x000000014003F400
void sub_000000014003F400()
{
    g_0000000141E2A1F0 = _create_locale(0, g_000000014172B448);
}
