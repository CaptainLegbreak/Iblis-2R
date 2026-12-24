// A functor's copy into caller-provided storage (the compiler's placement copy: base vtable, member, then the
// derived vtable), written out as stores.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* g_000000014164CE98[];   // 0x000000014164CE98

struct sub_0000000140552500Strc
{
    const void* const* pVTable;
    bool b8;
};

// 0x0000000140552500
sub_0000000140552500Strc* sub_0000000140552500(const sub_0000000140552500Strc* p, sub_0000000140552500Strc* pMem)
{
    pMem->pVTable = g_000000014162BCF0;
    pMem->b8 = p->b8;
    pMem->pVTable = (const void* const*)g_000000014164CE98;
    return pMem;
}
