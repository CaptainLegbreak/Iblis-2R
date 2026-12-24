// The virtual move of a two-pointer callable: base vtable, captured values moved out, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141713980[];   // 0x0000000141713980

struct Callable_1412F61F0
{
	void** pVtbl;
	void* pFirst;
	void* pSecond;
};

// 0x00000001412F61F0
Callable_1412F61F0* sub_00000001412F61F0(Callable_1412F61F0* pThis, Callable_1412F61F0* pWhere)
{
	pWhere->pVtbl = g_000000014162B7F8;
	pWhere->pFirst = pThis->pFirst;
	pWhere->pSecond = pThis->pSecond;
	pThis->pFirst = nullptr;
	pThis->pSecond = nullptr;
	pWhere->pVtbl = g_0000000141713980;
	return pWhere;
}
