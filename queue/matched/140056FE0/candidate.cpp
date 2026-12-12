extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000142621C98;   // 0x0000000142621C98

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140056FE0
void sub_0000000140056FE0()
{
    g_0000000142621C98 = g_0000000141D38140;
}
