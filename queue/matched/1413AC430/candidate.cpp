// The virtual move of a two-pointer callable: base vtable, captured values moved out, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141803290[];   // 0x0000000141803290

struct Callable_1413AC430
{
	void** pVtbl;
	void* pFirst;
	void* pSecond;
};

// 0x00000001413AC430
Callable_1413AC430* sub_00000001413AC430(Callable_1413AC430* pThis, Callable_1413AC430* pWhere)
{
	pWhere->pVtbl = g_0000000141717548;
	pWhere->pFirst = pThis->pFirst;
	pWhere->pSecond = pThis->pSecond;
	pThis->pFirst = nullptr;
	pThis->pSecond = nullptr;
	pWhere->pVtbl = g_0000000141803290;
	return pWhere;
}
