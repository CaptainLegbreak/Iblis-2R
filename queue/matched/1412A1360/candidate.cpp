// The virtual move of a callable: base vtable, the owned pointer pair taken from the source, the last field copied, derived vtable.
inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170A138[];   // 0x000000014170A138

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

// 0x00000001412A1360
PairCallable* sub_00000001412A1360(PairCallable* pThis, PairCallable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->capture) PairCapture(static_cast<PairCapture&&>(pThis->capture));
    pWhere->pVtbl = g_000000014170A138;
    return pWhere;
}
