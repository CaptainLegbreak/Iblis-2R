// Dynamic initializer (stands for the compiler's ??__E symbol): a global timer starts at the current time
// (0x140A57580) with its count and elapsed time cleared; its destructor 0x141C8A2B0 is registered with atexit.

double sub_0000000140A57580();   // 0x0000000140A57580
extern double g_00000001434C6ED8;   // 0x00000001434C6ED8
extern long long g_00000001434C6EE0;   // 0x00000001434C6EE0
extern double g_00000001434C6EE8;   // 0x00000001434C6EE8
void sub_0000000141C8A2B0();   // 0x0000000141C8A2B0
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014004A8F0
void sub_000000014004A8F0()
{
    g_00000001434C6ED8 = sub_0000000140A57580();
    g_00000001434C6EE0 = 0;
    g_00000001434C6EE8 = 0.0;
    atexit(sub_0000000141C8A2B0);
}
