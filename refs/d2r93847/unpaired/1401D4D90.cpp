// DebugPanel callable holder: clone into the given storage (std::function-style _Copy): the base vtable first,
// the held callable copied at +0x10, then this class's vtable. Written as a plain function standing for the
// compiler-made virtual member.

struct sub_00000001401D4D90_Callable
{
    void* aStorage[2];
};

struct sub_00000001401D4D90_Holder
{
    const void* pVtable;
    void* pUnk08;
    sub_00000001401D4D90_Callable tCallable;
};

void sub_00000001401D0460(sub_00000001401D4D90_Callable* pDest, const sub_00000001401D4D90_Callable* pSource);   // 0x00000001401D0460
extern const void* const g_0000000141E32768;   // 0x0000000141E32768
extern const void* const g_0000000141CDD000;   // 0x0000000141CDD000

// 0x00000001401D4D90
sub_00000001401D4D90_Holder* sub_00000001401D4D90(const sub_00000001401D4D90_Holder* pThis, sub_00000001401D4D90_Holder* pWhere)
{
    pWhere->pVtable = &g_0000000141E32768;
    sub_00000001401D0460(&pWhere->tCallable, &pThis->tCallable);
    pWhere->pVtable = &g_0000000141CDD000;
    return pWhere;
}
