extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_000000014253213C;   // 0x000000014253213C

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140056ED0
void sub_0000000140056ED0()
{
    g_000000014253213C = g_0000000141C48F60;
}
