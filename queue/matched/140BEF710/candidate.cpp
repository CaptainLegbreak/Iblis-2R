struct Pair_1405F2ED0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct alignas(16) Arg_1405F2ED0
{
    Arg_1405F2ED0(const Pair_1405F2ED0& tPair) : pFirst(tPair.pFirst), pSecond(tPair.pSecond) {}
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Ctx_1405F2ED0
{
    void* pTarget;                          // 0x00
    Pair_1405F2ED0* pA;                     // 0x08
    Pair_1405F2ED0* pB;                     // 0x10
    bool bActive;                           // 0x18
};

void sub_00000001405F3930(void* pTarget, Arg_1405F2ED0 tA, Arg_1405F2ED0 tB);   // 0x0000000140BEFD60

inline void Invoke(void* pTarget, Arg_1405F2ED0 tA, Arg_1405F2ED0 tB)
{
    sub_00000001405F3930(pTarget, tA, tB);
}

// When active, calls the handler with the target and both pairs converted to 16-byte aligned arguments.
// 0x0000000140BEF710
void sub_0000000140BEF710(Ctx_1405F2ED0* pCtx)
{
    if (pCtx->bActive)
        Invoke(pCtx->pTarget, *pCtx->pA, *pCtx->pB);
}
