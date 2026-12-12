extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000142621CDC;   // 0x0000000142621CDC

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x0000000140057010
void sub_0000000140057010()
{
    g_0000000142621CDC = g_0000000141D38140;
}
