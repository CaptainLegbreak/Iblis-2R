// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void* sub_0000000140C80E20(void* pTo, const void* pFrom);   // 0x0000000140C80E20
extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_0000000141761718[];   // 0x00000001417929D8

// 0x0000000140C81000
void** sub_0000000140C81000(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    sub_0000000140C80E20(&pWhere[1], &pThis[1]);
    pWhere[0] = g_0000000141761718;
    return pWhere;
}
