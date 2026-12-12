// Registers a callback for a freshly allocated id pair.
int sub_000000014053D680();   // 0x000000014053D680
void sub_00000001408AE660();   // 0x00000001408AE660

struct IdPair_1408AE6B0
{
    int nFirst;
    int nSecond;
};

struct Callback_1408AE6B0
{
    Callback_1408AE6B0(const IdPair_1408AE6B0& tPair, void (*pfnHandler)()) : nId(tPair.nSecond), pfnHandler(pfnHandler) {}

    int nId;
    void (*pfnHandler)();
};

struct Registry_1408AE6B0
{
    char aPad0[0x8];
};

extern Registry_1408AE6B0 g_0000000141E29410;   // 0x0000000141E29410

inline IdPair_1408AE6B0 MakePair()
{
    IdPair_1408AE6B0 tPair;
    tPair.nFirst = sub_000000014053D680();
    tPair.nSecond = sub_000000014053D680();
    return tPair;
}

void sub_00000001406E84E0(Registry_1408AE6B0* pRegistry, IdPair_1408AE6B0* pPair, Callback_1408AE6B0* pCallback);   // 0x00000001406E84E0

// 0x00000001408AE6B0
void sub_00000001408AE6B0()
{
    IdPair_1408AE6B0 tPair = MakePair();
    Callback_1408AE6B0 tCallback(tPair, sub_00000001408AE660);
    sub_00000001406E84E0(&g_0000000141E29410, &tPair, &tCallback);
}
