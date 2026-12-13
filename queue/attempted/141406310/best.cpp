// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void sub_000000014008D6F0(void* pTo, const void* pFrom);   // 0x000000014008D6F0
extern char g_0000000141717548[];   // 0x0000000141717548
extern char g_000000014180B290[];   // 0x000000014180B290

// 0x0000000141406310
void** sub_0000000141406310(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    sub_000000014008D6F0(&pWhere[1], &pThis[1]);
    pWhere[0] = g_000000014180B290;
    return pWhere;
}
