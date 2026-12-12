extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000142621D40;   // 0x0000000142621D40

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140057040
void sub_0000000140057040()
{
    g_0000000142621D40 = g_0000000141D38140;
}
