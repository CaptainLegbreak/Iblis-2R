// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void Array_14005FBB0(void* pDest, const void* pSource);   // 0x000000014005FBB0
extern void* g_000000014162BBF0[];   // 0x000000014162BBF0
extern char g_000000014165A6C8[];   // 0x000000014165A6C8

// 0x000000014065EC90
void** sub_000000014065EC90(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162BBF0;
    Array_14005FBB0(&pWhere[1], &pThis[1]);
    pWhere[0] = g_000000014165A6C8;
    return pWhere;
}
