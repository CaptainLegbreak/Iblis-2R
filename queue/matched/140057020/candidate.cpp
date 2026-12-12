extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000142621CF0;   // 0x0000000142621CF0

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140057020
void sub_0000000140057020()
{
    g_0000000142621CF0 = g_0000000141D38140;
}
