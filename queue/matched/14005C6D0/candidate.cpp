extern "C" int __cdecl atexit(void (__cdecl* pfn)());

extern unsigned int g_0000000141EBE590;   // 0x0000000141EBE590

void __cdecl sub_00000001415DBC10();   // 0x00000001415DBC10

// 0x000000014005C6D0
void sub_000000014005C6D0()
{
    g_0000000141EBE590 &= ~0x100u;
    atexit(sub_00000001415DBC10);
}
