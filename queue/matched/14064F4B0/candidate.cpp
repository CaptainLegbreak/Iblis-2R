// A functor's copy into caller-provided storage (the compiler's placement copy: base vtable, member, then the
// derived vtable), written out as stores.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* g_000000014173CC00[];   // 0x000000014173CC00

struct sub_000000014064F4B0Strc
{
    const void* const* pVTable;
    bool b8;
};

// 0x000000014064F4B0
sub_000000014064F4B0Strc* sub_000000014064F4B0(const sub_000000014064F4B0Strc* p, sub_000000014064F4B0Strc* pMem)
{
    pMem->pVTable = g_0000000141717B20;
    pMem->b8 = p->b8;
    pMem->pVTable = (const void* const*)g_000000014173CC00;
    return pMem;
}
