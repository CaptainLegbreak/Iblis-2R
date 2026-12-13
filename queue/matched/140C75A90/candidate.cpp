// The virtual move of a three-field callable: base vtable, the fields with the owned pointer taken, derived vtable.
inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141791B38[];   // 0x0000000141791B38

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

// 0x0000000140C75A90
Callable* sub_0000000140C75A90(Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->capture) Capture(static_cast<Capture&&>(pThis->capture));
    pWhere->pVtbl = g_0000000141791B38;
    return pWhere;
}
