// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void sub_00000001405ADE10(void* pTo, const void* pFrom);   // 0x00000001405ADE10
extern char g_0000000141717B20[];   // 0x0000000141717B20
extern char g_0000000141758ED0[];   // 0x0000000141758ED0

// 0x0000000140847CF0
void** sub_0000000140847CF0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717B20;
    sub_00000001405ADE10(&pWhere[1], &pThis[1]);
    pWhere[0] = g_0000000141758ED0;
    return pWhere;
}
