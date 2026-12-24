extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_00000001425321E0;   // 0x00000001425321E0

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140056F40
void sub_0000000140056F40()
{
    g_00000001425321E0 = g_0000000141C48F60;
}
