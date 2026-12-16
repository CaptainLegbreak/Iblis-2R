// Fatal stop: runs the installed handler if there is one, then writes to address zero to crash.
typedef void (*Handler_140BECC70)();
extern Handler_140BECC70 g_0000000141F40E08;   // 0x0000000141F40E08

// 0x0000000140BECC70
void sub_0000000140BECC70()
{
    if (g_0000000141F40E08)
        g_0000000141F40E08();
    *(volatile char*)0 = 0;
}
