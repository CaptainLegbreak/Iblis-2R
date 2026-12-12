extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000142621C9C;   // 0x0000000142621C9C

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140056FD0
void sub_0000000140056FD0()
{
    g_0000000142621C9C = g_0000000141D38140;
}
