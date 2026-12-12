// A functor's copy into caller-provided storage (the compiler's placement copy: base vtable, member, then the
// derived vtable), written out as stores.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* const g_0000000141736408[];   // 0x0000000141736408

struct sub_00000001404D5470Strc
{
    const void* const* pVTable;
    bool b8;
};

// 0x00000001404D5470
sub_00000001404D5470Strc* sub_00000001404D5470(const sub_00000001404D5470Strc* p, sub_00000001404D5470Strc* pMem)
{
    pMem->pVTable = g_0000000141717B20;
    pMem->b8 = p->b8;
    pMem->pVTable = g_0000000141736408;
    return pMem;
}
