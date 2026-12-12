extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000142621D48;   // 0x0000000142621D48

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x00000001400570B0
void sub_00000001400570B0()
{
    g_0000000142621D48 = g_0000000141D38140;
}
