struct Pair_140662810
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct alignas(16) Arg_140662810
{
    Arg_140662810(const Pair_140662810& tPair) : pFirst(tPair.pFirst), pSecond(tPair.pSecond) {}
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Ctx_140662810
{
    void* pTarget;                          // 0x00
    Pair_140662810* pA;                     // 0x08
    Pair_140662810* pB;                     // 0x10
    bool bActive;                           // 0x18
};

void sub_0000000140663270(void* pTarget, Arg_140662810 tA, Arg_140662810 tB);   // 0x0000000140155100

inline void Invoke(void* pTarget, Arg_140662810 tA, Arg_140662810 tB)
{
    sub_0000000140663270(pTarget, tA, tB);
}

// When active, calls the handler with the target and both pairs converted to 16-byte aligned arguments.
// 0x0000000140155090
void sub_0000000140155090(Ctx_140662810* pCtx)
{
    if (pCtx->bActive)
        Invoke(pCtx->pTarget, *pCtx->pA, *pCtx->pB);
}
