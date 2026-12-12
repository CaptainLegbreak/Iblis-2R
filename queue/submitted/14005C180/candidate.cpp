extern long long g_0000000141D27638[];   // 0x0000000141D27638
extern long long g_0000000141D27670[];   // 0x0000000141D27670
extern long long g_0000000141D27630;   // 0x0000000141D27630

// 0x000000014005C180
void sub_000000014005C180()
{
    long long nTotal = 0;
    long long* p = g_0000000141D27638;
    do
    {
        nTotal += *p;
        ++p;
    } while (p != g_0000000141D27670);
    g_0000000141D27630 = nTotal / 1000000;
}
