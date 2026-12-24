extern long long g_0000000141C38428[];   // 0x0000000141C38428
extern long long g_0000000141C38460[];   // 0x0000000141C38460
extern long long g_0000000141C38420;   // 0x0000000141C38420

// 0x000000014005C1F0
void sub_000000014005C1F0()
{
    long long nTotal = 0;
    long long* p = g_0000000141C38428;
    do
    {
        nTotal += *p;
        ++p;
    } while (p != g_0000000141C38460);
    g_0000000141C38420 = nTotal / 1000000;
}
