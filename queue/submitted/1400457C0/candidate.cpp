extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

extern char g_0000000141D14F40[]; // 0x0000000141D14F40
extern unsigned long long g_0000000141D14F48; // 0x0000000141D14F48
void sub_00000001415BE230(); // 0x00000001415BE230

// 0x00000001400457C0
int sub_00000001400457C0()
{
    g_0000000141D14F48 = reinterpret_cast<unsigned long long>(g_0000000141D14F40) | 1;
    return atexit(sub_00000001415BE230);
}
