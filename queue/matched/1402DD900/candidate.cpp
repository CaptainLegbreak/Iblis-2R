// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void sub_0000000140940200(void* pTo, const void* pFrom);   // 0x00000001402DDB40
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_00000001416459D0[];   // 0x00000001416459D0

// 0x00000001402DD900
void** sub_00000001402DD900(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    sub_0000000140940200(&pWhere[1], &pThis[1]);
    pWhere[0] = g_00000001416459D0;
    return pWhere;
}
