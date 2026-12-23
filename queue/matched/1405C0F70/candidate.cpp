// A functor's copy into caller-provided storage (the compiler's placement copy: base vtable, member, then the
// derived vtable), written out as stores.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* g_0000000141739A70[];   // 0x0000000141739A70

struct sub_00000001405C0F70Strc
{
    const void* const* pVTable;
    bool b8;
};

// 0x00000001405C0F70
sub_00000001405C0F70Strc* sub_00000001405C0F70(const sub_00000001405C0F70Strc* p, sub_00000001405C0F70Strc* pMem)
{
    pMem->pVTable = g_0000000141717B20;
    pMem->b8 = p->b8;
    pMem->pVTable = (const void* const*)g_0000000141739A70;
    return pMem;
}
