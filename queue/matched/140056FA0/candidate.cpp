extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_00000001425321E4;   // 0x00000001425321E4

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140056FA0
void sub_0000000140056FA0()
{
    g_00000001425321E4 = g_0000000141C48F60;
}
