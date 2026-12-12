// The virtual move of a callable: base vtable, captured values moved out, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014173B100[];   // 0x000000014173B100

struct Callable_1405F7B40
{
	void** pVtbl;     // +0x00
	int nValue;       // +0x08
	void* pFirst;     // +0x10
	void* pSecond;    // +0x18
};

// 0x00000001405F7B40
Callable_1405F7B40* sub_00000001405F7B40(Callable_1405F7B40* pThis, Callable_1405F7B40* pWhere)
{
	pWhere->pVtbl = g_0000000141717548;
	pWhere->nValue = pThis->nValue;
	pWhere->pFirst = pThis->pFirst;
	pWhere->pSecond = pThis->pSecond;
	pThis->pFirst = nullptr;
	pThis->pSecond = nullptr;
	pWhere->pVtbl = g_000000014173B100;
	return pWhere;
}
