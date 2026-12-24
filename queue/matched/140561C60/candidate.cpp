// The virtual move of a callable: base vtable, captured values moved out, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164CCE0[];   // 0x000000014164CCE0

struct Callable_140561C60
{
	void** pVtbl;     // +0x00
	int nValue;       // +0x08
	void* pFirst;     // +0x10
	void* pSecond;    // +0x18
};

// 0x0000000140561C60
Callable_140561C60* sub_0000000140561C60(Callable_140561C60* pThis, Callable_140561C60* pWhere)
{
	pWhere->pVtbl = g_000000014162B7F8;
	pWhere->nValue = pThis->nValue;
	pWhere->pFirst = pThis->pFirst;
	pWhere->pSecond = pThis->pSecond;
	pThis->pFirst = nullptr;
	pThis->pSecond = nullptr;
	pWhere->pVtbl = g_000000014164CCE0;
	return pWhere;
}
