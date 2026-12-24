extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

extern char g_0000000141C26D90[]; // 0x0000000141C26D90
extern unsigned long long g_0000000141C26D98; // 0x0000000141C26D98
void sub_000000014152FA90(); // 0x000000014152FA90

// 0x0000000140045710
int sub_0000000140045710()
{
    g_0000000141C26D98 = reinterpret_cast<unsigned long long>(g_0000000141C26D90) | 1;
    return atexit(sub_000000014152FA90);
}
