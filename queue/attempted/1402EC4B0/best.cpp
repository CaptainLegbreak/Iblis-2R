// A functor's copy into caller-provided storage (the compiler's placement copy: base vtable, member, then the
// derived vtable), written out as stores.
extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_000000014172EE08[];   // 0x000000014172EE08

struct sub_00000001402EC4B0Strc
{
    const void* const* pVTable;
    bool b8;
};

// 0x00000001402EC4B0
sub_00000001402EC4B0Strc* sub_00000001402EC4B0(const sub_00000001402EC4B0Strc* p, sub_00000001402EC4B0Strc* pMem)
{
    pMem->pVTable = g_0000000141717548;
    pMem->b8 = p->b8;
    pMem->pVTable = g_000000014172EE08;
    return pMem;
}
