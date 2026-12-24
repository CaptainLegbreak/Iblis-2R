struct alignas(16) Capture_1409095D0
{
    float a[32];

    // read through a member: the source is then known to be 16-byte aligned (movaps loads)
    const Capture_1409095D0& Get() const { return *this; }
};
struct Functor_1409095D0
{
    const void* volatile pVtbl;             // 0x00
    Capture_1409095D0 tCapture;             // 0x10
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const void* const g_0000000141672290[];   // 0x0000000141672290

// Copies the callable: base vtable, the 0x80 captured bytes, own vtable.
// 0x00000001409095D0
Functor_1409095D0* sub_00000001409095D0(const Functor_1409095D0* pThis, Functor_1409095D0* pWhere)
{
    pWhere->pVtbl = (const void* const*)g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture.Get();
    pWhere->pVtbl = g_0000000141672290;
    return pWhere;
}
