bool sub_00000001409EED50();   // 0x00000001409EED50
// The load is kept as a separate mov + test: the original likely reads a std::atomic<int>; volatile stands in.
extern volatile int g_00000001434C4080;   // 0x00000001434C4080

// 0x00000001409FC2B0
void sub_00000001409FC2B0()
{
    if (!g_00000001434C4080)
    {
        g_00000001434C4080 = sub_00000001409EED50() ? 1 : 2;
    }
}
