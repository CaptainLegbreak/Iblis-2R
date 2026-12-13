struct Pair_1406627A0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct alignas(16) Arg_1406627A0
{
    Arg_1406627A0(const Pair_1406627A0& tPair) : pFirst(tPair.pFirst), pSecond(tPair.pSecond) {}
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Ctx_1406627A0
{
    void* pTarget;                          // 0x00
    Pair_1406627A0* pA;                     // 0x08
    Pair_1406627A0* pB;                     // 0x10
    bool bActive;                           // 0x18
};

void sub_0000000140663800(void* pTarget, Arg_1406627A0 tA, Arg_1406627A0 tB);   // 0x0000000140663800

inline void Invoke(void* pTarget, Arg_1406627A0 tA, Arg_1406627A0 tB)
{
    sub_0000000140663800(pTarget, tA, tB);
}

// When active, calls the handler with the target and both pairs converted to 16-byte aligned arguments.
// 0x00000001406627A0
void sub_00000001406627A0(Ctx_1406627A0* pCtx)
{
    if (pCtx->bActive)
        Invoke(pCtx->pTarget, *pCtx->pA, *pCtx->pB);
}
