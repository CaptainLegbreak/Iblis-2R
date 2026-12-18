// Dynamic initializer (stands for the compiler's ??__E symbol): a global timer starts at the current time
// (0x140A57580) with its count and elapsed time cleared; its destructor 0x141C8D430 is registered with atexit.

double sub_0000000140A57580();   // 0x0000000140A57580
extern double g_000000014353E7D8;   // 0x000000014353E7D8
extern unsigned long long g_000000014353E7E0;   // 0x000000014353E7E0
extern double g_000000014353E7E8;   // 0x000000014353E7E8
void sub_0000000141C8D430();   // 0x0000000141C8D430
extern "C" int __cdecl atexit(void (__cdecl* pfFunction)());   // 0x00000001412D1034

// 0x000000014004DB60
void sub_000000014004DB60()
{
    g_000000014353E7D8 = sub_0000000140A57580();
    g_000000014353E7E0 = 0;
    g_000000014353E7E8 = 0.0;
    atexit(sub_0000000141C8D430);
}
