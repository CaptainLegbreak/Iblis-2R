// A functor's copy into caller-provided storage (the compiler's placement copy: base vtable, member, then the
// derived vtable), written out as stores.
extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_0000000141738900[];   // 0x0000000141738900

struct sub_0000000140528890Strc
{
    const void* const* pVTable;
    bool b8;
};

// 0x0000000140528890
sub_0000000140528890Strc* sub_0000000140528890(const sub_0000000140528890Strc* p, sub_0000000140528890Strc* pMem)
{
    pMem->pVTable = g_0000000141717548;
    pMem->b8 = p->b8;
    pMem->pVTable = g_0000000141738900;
    return pMem;
}
