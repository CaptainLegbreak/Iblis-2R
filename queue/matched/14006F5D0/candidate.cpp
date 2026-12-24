// Adds the elapsed amount to a running total and reports it in whole 120-unit chunks once one has built up.
bool sub_000000014006EFD0();   // 0x000000014006EFD0
void sub_000000014012DD10(int nChunks);   // 0x000000014012DD10
extern int g_0000000141C79064;   // 0x0000000141C79064
extern int g_0000000141E79248;   // 0x0000000141E79248

struct Tick_14006F5D0
{
    char pad00[0x10];
    int nSeconds;                   // 0x10
};

inline int Abs_14006F5D0(int n)
{
    return n < 0 ? -n : n;
}

// 0x000000014006F5D0
bool sub_000000014006F5D0(Tick_14006F5D0* pTick)
{
    if (!sub_000000014006EFD0() || !g_0000000141C79064)
    {
        return false;
    }

    g_0000000141E79248 += pTick->nSeconds;
    if (Abs_14006F5D0(g_0000000141E79248) >= 120)
    {
        sub_000000014012DD10(g_0000000141E79248 / 120);
        g_0000000141E79248 = 0;
    }
    return true;
}
