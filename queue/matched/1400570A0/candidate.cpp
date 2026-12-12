extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000142621D44;   // 0x0000000142621D44

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x00000001400570A0
void sub_00000001400570A0()
{
    g_0000000142621D44 = g_0000000141D38140;
}
