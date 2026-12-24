// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void String_14025D300(void* pTo, void* pFrom);   // 0x000000014025D300
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166F968[];   // 0x000000014166F968

// 0x00000001408B0BE0
void** sub_00000001408B0BE0(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    String_14025D300(&pWhere[1], &pThis[1]);
    pWhere[0] = (char*)g_000000014166F968;
    return pWhere;
}
