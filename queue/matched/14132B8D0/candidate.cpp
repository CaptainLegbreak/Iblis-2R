// The virtual move of a callable: base vtable, the first field copied, the owned pointer pair taken from the source, derived vtable.
inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F8118[];   // 0x00000001417F8118

struct OwnedPair
{
    void* pFirst;
    void* pSecond;
    OwnedPair(OwnedPair&& other) : pFirst(other.pFirst), pSecond(other.pSecond) { other.pFirst = nullptr; other.pSecond = nullptr; }
};

struct PairCapture
{
    void* pFirst;
    OwnedPair owned;
};

struct PairCallable
{
    void** pVtbl;
    PairCapture capture;
};

// 0x000000014132B8D0
PairCallable* sub_000000014132B8D0(PairCallable* pThis, PairCallable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->capture) PairCapture(static_cast<PairCapture&&>(pThis->capture));
    pWhere->pVtbl = g_00000001417F8118;
    return pWhere;
}
