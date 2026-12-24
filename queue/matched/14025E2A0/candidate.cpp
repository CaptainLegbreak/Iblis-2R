// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void Entry_14025D280(void* pTo, const void* pFrom);   // 0x000000014025D280
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_000000014163DD30[];   // 0x000000014163DD30

// 0x000000014025E2A0
void** sub_000000014025E2A0(void** pThis, void** pWhere)
{
    pWhere[0] = (char*)g_000000014162BCF0;
    Entry_14025D280(&pWhere[1], &pThis[1]);
    pWhere[0] = g_000000014163DD30;
    return pWhere;
}
