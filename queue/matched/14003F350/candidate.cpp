extern "C" void* __cdecl _create_locale(int category, const char* locale);

extern void* g_0000000141D3AF40; // 0x0000000141D3AF40

// 0x000000014003F350
void sub_000000014003F350()
{
    g_0000000141D3AF40 = _create_locale(0, "C");
}
