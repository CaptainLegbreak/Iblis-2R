// A functor's copy into caller-provided storage (the compiler's placement copy: base vtable, member, then the
// derived vtable), written out as stores.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* g_000000014164FF90[];   // 0x000000014164FF90

struct sub_00000001405DFB90Strc
{
    const void* const* pVTable;
    bool b8;
};

// 0x00000001405DFB90
sub_00000001405DFB90Strc* sub_00000001405DFB90(const sub_00000001405DFB90Strc* p, sub_00000001405DFB90Strc* pMem)
{
    pMem->pVTable = g_000000014162BCF0;
    pMem->b8 = p->b8;
    pMem->pVTable = (const void* const*)g_000000014164FF90;
    return pMem;
}
