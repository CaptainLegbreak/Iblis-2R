// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void sub_000000014008D6F0(void* pTo, const void* pFrom);   // 0x000000014008D6F0
extern char g_0000000141717548[];   // 0x0000000141717548
extern char g_0000000141808D88[];   // 0x0000000141808D88

// 0x00000001413EFBA0
void** sub_00000001413EFBA0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    sub_000000014008D6F0(&pWhere[1], &pThis[1]);
    pWhere[0] = g_0000000141808D88;
    return pWhere;
}
