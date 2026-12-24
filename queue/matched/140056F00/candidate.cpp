extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_0000000142532178;   // 0x0000000142532178

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140056F00
void sub_0000000140056F00()
{
    g_0000000142532178 = g_0000000141C48F60;
}
