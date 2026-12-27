extern bool g_0000000141C64C30;   // 0x0000000141C64C30
extern bool g_0000000141C64C33;   // 0x0000000141C64C33
extern bool g_0000000141C64C34;   // 0x0000000141C64C34
extern bool g_0000000141C64C35;   // 0x0000000141C64C35
extern unsigned long long g_0000000141C75CA0;   // 0x0000000141C75CA0
extern unsigned long long g_0000000141C75CA8;   // 0x0000000141C75CA8
void sub_00000001414B74B0();   // 0x00000001414B74B0
void sub_00000001414B0E10();   // 0x00000001414B0E10
void sub_00000001414B5220(void* pArg);   // 0x00000001414B5220
void sub_00000001414B3C70(void* pArg);   // 0x00000001414B3C70
extern "C" unsigned long long _beginthread(void (*pfnStart)(void*), unsigned int nStackSize, void* pArg);   // 0x00000001414FBC68

// Starts the two worker threads once; false when one can't be started.
// 0x00000001414B2400
bool sub_00000001414B2400()
{
    if (!g_0000000141C64C30)
    {
        sub_00000001414B74B0();
        sub_00000001414B0E10();
        g_0000000141C64C34 = true;
        g_0000000141C64C33 = true;
        g_0000000141C64C35 = true;
        g_0000000141C64C30 = true;
        g_0000000141C75CA0 = _beginthread(sub_00000001414B5220, 0, nullptr);
        if (g_0000000141C75CA0 == -1)
            return false;
        g_0000000141C75CA8 = _beginthread(sub_00000001414B3C70, 0, nullptr);
        if (g_0000000141C75CA8 == -1)
            return false;
    }
    return true;
}
