// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void Entry_1402A4FD0(void* pTo, const void* pFrom);   // 0x00000001402A4FD0
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern char g_000000014172A160[];   // 0x000000014172A160

// 0x00000001402A5FF0
void** sub_00000001402A5FF0(void** pThis, void** pWhere)
{
    pWhere[0] = (char*)g_0000000141717B20;
    Entry_1402A4FD0(&pWhere[1], &pThis[1]);
    pWhere[0] = g_000000014172A160;
    return pWhere;
}
