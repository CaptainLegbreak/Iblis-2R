// The virtual move of a two-pointer callable: base vtable, captured values moved out, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417161C0[];   // 0x00000001417161C0

struct Callable_14131D5D0
{
	void** pVtbl;
	void* pFirst;
	void* pSecond;
};

// 0x000000014131D5D0
Callable_14131D5D0* sub_000000014131D5D0(Callable_14131D5D0* pThis, Callable_14131D5D0* pWhere)
{
	pWhere->pVtbl = g_000000014162B7F8;
	pWhere->pFirst = pThis->pFirst;
	pWhere->pSecond = pThis->pSecond;
	pThis->pFirst = nullptr;
	pThis->pSecond = nullptr;
	pWhere->pVtbl = g_00000001417161C0;
	return pWhere;
}
