// The virtual move of a callable: base vtable, the owned pointer pair taken from the source, the last field copied, derived vtable.
inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F7A20[];   // 0x00000001417F7A20

struct OwnedPair
{
    void* pFirst;
    void* pSecond;
    OwnedPair(OwnedPair&& other) : pFirst(other.pFirst), pSecond(other.pSecond) { other.pFirst = nullptr; other.pSecond = nullptr; }
};

struct PairCapture
{
    OwnedPair owned;
    void* pLast;
};

struct PairCallable
{
    void** pVtbl;
    PairCapture capture;
};

// 0x00000001413277B0
PairCallable* sub_00000001413277B0(PairCallable* pThis, PairCallable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->capture) PairCapture(static_cast<PairCapture&&>(pThis->capture));
    pWhere->pVtbl = g_00000001417F7A20;
    return pWhere;
}
