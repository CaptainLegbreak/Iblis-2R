extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_000000014253217C;   // 0x000000014253217C

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140056F10
void sub_0000000140056F10()
{
    g_000000014253217C = g_0000000141C48F60;
}
