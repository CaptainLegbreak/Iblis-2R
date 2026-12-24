extern "C" int __cdecl atexit(void (__cdecl* pfn)());

extern unsigned int g_0000000141DCF2B8;   // 0x0000000141DCF2B8

void __cdecl sub_000000014154D340();   // 0x000000014154D340

// 0x000000014005C740
void sub_000000014005C740()
{
    g_0000000141DCF2B8 &= ~0x100u;
    atexit(sub_000000014154D340);
}
