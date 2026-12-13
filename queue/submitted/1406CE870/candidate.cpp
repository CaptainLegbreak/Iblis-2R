// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void sub_0000000140064AB0(void* pDest, const void* pSource);   // 0x0000000140064AB0
extern void* g_0000000141717A20[];   // 0x0000000141717A20
extern char g_0000000141761718[];   // 0x0000000141747148

// 0x00000001406CE870
void** sub_00000001406CE870(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717A20;
    sub_0000000140064AB0(&pWhere[1], &pThis[1]);
    pWhere[0] = g_0000000141761718;
    return pWhere;
}
