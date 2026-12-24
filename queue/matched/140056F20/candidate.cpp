extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_0000000142532190;   // 0x0000000142532190

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140056F20
void sub_0000000140056F20()
{
    g_0000000142532190 = g_0000000141C48F60;
}
