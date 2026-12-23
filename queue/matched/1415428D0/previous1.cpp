typedef void (*sub_00000001415428D0Fn)(void* p);
extern sub_00000001415428D0Fn g_0000000141D653F0;   // 0x0000000141D653F0
void sub_000000014157AA04(void* p);   // 0x000000014157AA04
// iblis: differs it frees the block passed in rcx (operator delete), which the units declaring it void() leave out

// 0x00000001415428D0
void sub_00000001415428D0(void* p1, void* p)
{
    if (!p)
        return;
    if (g_0000000141D653F0)
        g_0000000141D653F0(p);
    else
        sub_000000014157AA04(p);
}
