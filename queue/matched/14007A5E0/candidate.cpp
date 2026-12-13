// Adds the elapsed amount to a running total and reports it in whole 120-unit chunks once one has built up.
bool sub_0000000140079D20();   // 0x0000000140079D20
void sub_0000000140158D30(int nChunks);   // 0x0000000140158D30
extern int g_0000000141D68288;   // 0x0000000141D68288
extern int g_0000000141F684C4;   // 0x0000000141F684C4

struct Tick_14007A5E0
{
    char pad00[0x10];
    int nSeconds;                   // 0x10
};

inline int Abs_14007A5E0(int n)
{
    return n < 0 ? -n : n;
}

// 0x000000014007A5E0
bool sub_000000014007A5E0(Tick_14007A5E0* pTick)
{
    if (!sub_0000000140079D20() || !g_0000000141D68288)
    {
        return false;
    }

    g_0000000141F684C4 += pTick->nSeconds;
    if (Abs_14007A5E0(g_0000000141F684C4) >= 120)
    {
        sub_0000000140158D30(g_0000000141F684C4 / 120);
        g_0000000141F684C4 = 0;
    }
    return true;
}
