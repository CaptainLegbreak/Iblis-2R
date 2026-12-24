extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_00000001425321E8;   // 0x00000001425321E8

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140056FB0
void sub_0000000140056FB0()
{
    g_00000001425321E8 = g_0000000141C48F60;
}
