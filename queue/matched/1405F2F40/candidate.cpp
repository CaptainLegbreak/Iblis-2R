struct Pair_1405F2F40
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct alignas(16) Arg_1405F2F40
{
    Arg_1405F2F40(const Pair_1405F2F40& tPair) : pFirst(tPair.pFirst), pSecond(tPair.pSecond) {}
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Ctx_1405F2F40
{
    void* pTarget;                          // 0x00
    Pair_1405F2F40* pA;                     // 0x08
    Pair_1405F2F40* pB;                     // 0x10
    bool bActive;                           // 0x18
};

void sub_00000001405F33A0(void* pTarget, Arg_1405F2F40 tA, Arg_1405F2F40 tB);   // 0x00000001405F33A0

inline void Invoke(void* pTarget, Arg_1405F2F40 tA, Arg_1405F2F40 tB)
{
    sub_00000001405F33A0(pTarget, tA, tB);
}

// When active, calls the handler with the target and both pairs converted to 16-byte aligned arguments.
// 0x00000001405F2F40
void sub_00000001405F2F40(Ctx_1405F2F40* pCtx)
{
    if (pCtx->bActive)
        Invoke(pCtx->pTarget, *pCtx->pA, *pCtx->pB);
}
