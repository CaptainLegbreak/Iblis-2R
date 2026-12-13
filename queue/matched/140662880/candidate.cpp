struct Pair_140662880
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct alignas(16) Arg_140662880
{
    Arg_140662880(const Pair_140662880& tPair) : pFirst(tPair.pFirst), pSecond(tPair.pSecond) {}
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Ctx_140662880
{
    void* pTarget;                          // 0x00
    Pair_140662880* pA;                     // 0x08
    Pair_140662880* pB;                     // 0x10
    bool bActive;                           // 0x18
};

void sub_0000000140662CE0(void* pTarget, Arg_140662880 tA, Arg_140662880 tB);   // 0x0000000140662CE0

inline void Invoke(void* pTarget, Arg_140662880 tA, Arg_140662880 tB)
{
    sub_0000000140662CE0(pTarget, tA, tB);
}

// When active, calls the handler with the target and both pairs converted to 16-byte aligned arguments.
// 0x0000000140662880
void sub_0000000140662880(Ctx_140662880* pCtx)
{
    if (pCtx->bActive)
        Invoke(pCtx->pTarget, *pCtx->pA, *pCtx->pB);
}
