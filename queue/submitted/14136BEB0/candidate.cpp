// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void sub_00000001409B2E50(void* pTo, const void* pFrom);   // 0x000000014136ACE0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_0000000141761718[];   // 0x00000001417FEE90

// 0x000000014136BEB0
void** sub_000000014136BEB0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    sub_00000001409B2E50(&pWhere[1], &pThis[1]);
    pWhere[0] = g_0000000141761718;
    return pWhere;
}
