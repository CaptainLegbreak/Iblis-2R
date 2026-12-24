// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void Record_140BB8CC0(void* pTo, const void* pFrom);   // 0x0000000140BB8CC0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A1420[];   // 0x00000001416A1420

// 0x0000000140BB9340
void** sub_0000000140BB9340(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    Record_140BB8CC0(&pWhere[1], &pThis[1]);
    pWhere[0] = g_00000001416A1420;
    return pWhere;
}
