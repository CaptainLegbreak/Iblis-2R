extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

extern char g_0000000141D15F70[]; // 0x0000000141D15F70
extern unsigned long long g_0000000141D15F78; // 0x0000000141D15F78
void sub_00000001415BE170(); // 0x00000001415BE170

// 0x0000000140045770
int sub_0000000140045770()
{
    g_0000000141D15F78 = reinterpret_cast<unsigned long long>(g_0000000141D15F70) | 1;
    return atexit(sub_00000001415BE170);
}
