typedef void (*sub_00000001407E2F40Fn)(void* p1, void* p3, int n4, int n5);
extern sub_00000001407E2F40Fn g_0000000141DE7270;   // 0x0000000141DE7270

// 0x00000001407E2F40
void sub_00000001407E2F40(void* p1, void* p2, void* p3, int n4, int n5)
{
    if (g_0000000141DE7270)
        g_0000000141DE7270(p1, p3, n4, n5);
}
