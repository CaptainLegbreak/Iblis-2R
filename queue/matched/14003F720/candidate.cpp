extern "C" void* __cdecl _create_locale(int category, const char* locale);

extern void* g_0000000141D3BC38; // 0x0000000141D3BC38

// 0x000000014003F720
void sub_000000014003F720()
{
    g_0000000141D3BC38 = _create_locale(0, "C");
}
