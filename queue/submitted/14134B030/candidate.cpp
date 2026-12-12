// The virtual move of a callable: base vtable, captures copied, the owned pointer moved out, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9EF8[];   // 0x00000001417F9EF8

struct Callable_14134B030
{
	void** pVtbl;     // +0x00
	void* pFirst;     // +0x08
	void* pSecond;    // +0x10
	void* pOwned;     // +0x18
};

// 0x000000014134B030
Callable_14134B030* sub_000000014134B030(Callable_14134B030* pThis, Callable_14134B030* pWhere)
{
	pWhere->pVtbl = g_0000000141717548;
	pWhere->pFirst = pThis->pFirst;
	pWhere->pSecond = pThis->pSecond;
	pWhere->pOwned = pThis->pOwned;
	pThis->pOwned = nullptr;
	pWhere->pVtbl = g_00000001417F9EF8;
	return pWhere;
}
