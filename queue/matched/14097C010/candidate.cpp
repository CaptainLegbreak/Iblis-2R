struct alignas(16) Capture_14097C010
{
    float a[32];

    // read through a member: the source is then known to be 16-byte aligned (movaps loads)
    const Capture_14097C010& Get() const { return *this; }
};
struct Functor_14097C010
{
    const void* volatile pVtbl;             // 0x00
    Capture_14097C010 tCapture;             // 0x10
};

extern void* g_0000000141717548[];   // 0x0000000141717548
// iblis: differs this unit's own types for the same values
extern const void* const g_000000014175E738[];   // 0x000000014175E738

// Copies the callable: base vtable, the 0x80 captured bytes, own vtable.
// 0x000000014097C010
Functor_14097C010* sub_000000014097C010(const Functor_14097C010* pThis, Functor_14097C010* pWhere)
{
    pWhere->pVtbl = (const void* const*)g_0000000141717548;
    pWhere->tCapture = pThis->tCapture.Get();
    pWhere->pVtbl = g_000000014175E738;
    return pWhere;
}
