struct sub_00000001408B9440Strc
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

static __forceinline bool sub_00000001408B9440IsIdle(const sub_00000001408B9440Strc* p)
{
    return p->nA == 0 || p->nB > 0;
}

static __forceinline bool sub_00000001408B9440IsDone(const sub_00000001408B9440Strc* p)
{
    return p->nA == 0 || p->nB == 0;
}

// 0x00000001408B9440
bool sub_00000001408B9440(sub_00000001408B9440Strc* p)
{
    if (p->nState == 7 || p->nCurrent != p->nTarget)
        return false;
    return sub_00000001408B9440IsIdle(p) || sub_00000001408B9440IsDone(p);
}
