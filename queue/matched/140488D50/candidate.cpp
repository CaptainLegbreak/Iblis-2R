// A functor's copy into caller-provided storage (the compiler's placement copy: base vtable, member, then the
// derived vtable), written out as stores.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* const g_0000000141649938[];   // 0x0000000141649938

struct sub_0000000140488D50Strc
{
    const void* const* pVTable;
    bool b8;
};

// 0x0000000140488D50
sub_0000000140488D50Strc* sub_0000000140488D50(const sub_0000000140488D50Strc* p, sub_0000000140488D50Strc* pMem)
{
    pMem->pVTable = g_000000014162BCF0;
    pMem->b8 = p->b8;
    pMem->pVTable = g_0000000141649938;
    return pMem;
}
