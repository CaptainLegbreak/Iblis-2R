// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void sub_00000001409B2E50(void* pTo, const void* pFrom);   // 0x0000000140C33C20
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178E910[];   // 0x000000014178E910

// 0x0000000140C34350
void** sub_0000000140C34350(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    sub_00000001409B2E50(&pWhere[1], &pThis[1]);
    pWhere[0] = g_000000014178E910;
    return pWhere;
}
