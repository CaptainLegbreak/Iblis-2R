// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void sub_0000000140111C30(void* pTo, const void* pFrom);   // 0x0000000140111C30
extern char g_0000000141717548[];   // 0x0000000141717548
extern char g_000000014175BEC0[];   // 0x000000014175BEC0

// 0x00000001408F86A0
void** sub_00000001408F86A0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    sub_0000000140111C30(&pWhere[1], &pThis[1]);
    pWhere[0] = g_000000014175BEC0;
    return pWhere;
}
