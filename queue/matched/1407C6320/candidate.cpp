// The virtual move of a callable: base vtable, the owned pointer pair taken from the source, the last field copied, derived vtable.
inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* g_00000001417541F0[];   // 0x00000001417541F0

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
    const void* const* pVtbl;
    PairCapture capture;
};

// 0x00000001407C6320
PairCallable* sub_00000001407C6320(PairCallable* pThis, PairCallable* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    new (&pWhere->capture) PairCapture(static_cast<PairCapture&&>(pThis->capture));
    pWhere->pVtbl = (const void* const*)g_00000001417541F0;
    return pWhere;
}
