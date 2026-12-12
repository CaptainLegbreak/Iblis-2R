// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void sub_0000000140111C30(void* pTo, const void* pFrom);   // 0x0000000140111C30
extern char g_0000000141717548[];   // 0x0000000141717548
extern char g_00000001417597B8[];   // 0x00000001417597B8

// 0x0000000140854760
void** sub_0000000140854760(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    sub_0000000140111C30(&pWhere[1], &pThis[1]);
    pWhere[0] = g_00000001417597B8;
    return pWhere;
}
