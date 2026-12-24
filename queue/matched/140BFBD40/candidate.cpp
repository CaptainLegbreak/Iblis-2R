// The virtual move of a three-field callable: base vtable, the fields with the owned pointer taken, derived vtable.
inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4720[];   // 0x00000001416A4720

struct OwnedPointer
{
    void* p;
    OwnedPointer(OwnedPointer&& other) : p(other.p) { other.p = nullptr; }
};

struct Capture
{
    void* pFirst;
    OwnedPointer owned;
    void* pLast;
};

struct Callable
{
    void** pVtbl;
    Capture capture;
};

// 0x0000000140BFBD40
Callable* sub_0000000140BFBD40(Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->capture) Capture(static_cast<Capture&&>(pThis->capture));
    pWhere->pVtbl = g_00000001416A4720;
    return pWhere;
}
