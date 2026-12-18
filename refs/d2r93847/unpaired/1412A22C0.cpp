// A global's dynamic initializer, written as a plain function (match.py cannot mark the compiler's ??__E symbol):
// stores what 0x140CEAED0 returns in 0x1429CADC0.

void* sub_0000000140CEAED0();   // 0x0000000140CEAED0
extern void* g_00000001429CADC0;   // 0x00000001429CADC0

// 0x00000001412A22C0
void sub_00000001412A22C0()
{
    g_00000001429CADC0 = sub_0000000140CEAED0();
}
