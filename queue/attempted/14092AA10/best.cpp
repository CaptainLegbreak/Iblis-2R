struct sub_000000014092AA10Strc
{
    char pad0[0x10];
    int nState;
    char pad14[0x34 - 0x14];
    int nA;
    volatile unsigned int nB;
    char pad3C[0x50 - 0x3C];
    int nCurrent;
    char pad54[0x60 - 0x54];
    int nTarget;
};

static __forceinline bool sub_000000014092AA10IsIdle(const sub_000000014092AA10Strc* p)
{
    return p->nA == 0 || p->nB > 0;
}

static __forceinline bool sub_000000014092AA10IsDone(const sub_000000014092AA10Strc* p)
{
    return p->nA == 0 || p->nB == 0;
}

// 0x000000014092AA10
bool sub_000000014092AA10(sub_000000014092AA10Strc* p)
{
    if (p->nState == 7 || p->nCurrent != p->nTarget)
        return false;
    return sub_000000014092AA10IsIdle(p) || sub_000000014092AA10IsDone(p);
}
