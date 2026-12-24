struct Pair_1405F2E60
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct alignas(16) Arg_1405F2E60
{
    Arg_1405F2E60(const Pair_1405F2E60& tPair) : pFirst(tPair.pFirst), pSecond(tPair.pSecond) {}
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Ctx_1405F2E60
{
    void* pTarget;                          // 0x00
    Pair_1405F2E60* pA;                     // 0x08
    Pair_1405F2E60* pB;                     // 0x10
    bool bActive;                           // 0x18
};

void sub_00000001405F3EC0(void* pTarget, Arg_1405F2E60 tA, Arg_1405F2E60 tB);   // 0x00000001405F3EC0

inline void Invoke(void* pTarget, Arg_1405F2E60 tA, Arg_1405F2E60 tB)
{
    sub_00000001405F3EC0(pTarget, tA, tB);
}

// When active, calls the handler with the target and both pairs converted to 16-byte aligned arguments.
// 0x00000001405F2E60
void sub_00000001405F2E60(Ctx_1405F2E60* pCtx)
{
    if (pCtx->bActive)
        Invoke(pCtx->pTarget, *pCtx->pA, *pCtx->pB);
}
