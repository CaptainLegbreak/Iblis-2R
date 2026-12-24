typedef void (*Hook20_140775150)(void* p1, void* p3, int n4, int n5);
extern Hook20_140775150 g_0000000141CF8058;   // 0x0000000141CF8058

// 0x0000000140771E20
void sub_0000000140771E20(void* p1, void* p2, void* p3, int n4, int n5)
{
    if (g_0000000141CF8058)
        g_0000000141CF8058(p1, p3, n4, n5);
}
