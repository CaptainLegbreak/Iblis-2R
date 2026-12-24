// Fatal stop: runs the installed handler if there is one, then writes to address zero to crash.
typedef void (*Handler_140B72080)();
extern Handler_140B72080 g_0000000141E51B98;   // 0x0000000141E51B98

// 0x0000000140B72080
void sub_0000000140B72080()
{
    if (g_0000000141E51B98)
        g_0000000141E51B98();
    *(volatile char*)0 = 0;
}
