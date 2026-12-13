// The virtual move of a two-pointer callable: base vtable, captured values moved out, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141800208[];   // 0x0000000141800208

struct Callable_1413849E0
{
	void** pVtbl;
	void* pFirst;
	void* pSecond;
};

// 0x00000001413849E0
Callable_1413849E0* sub_00000001413849E0(Callable_1413849E0* pThis, Callable_1413849E0* pWhere)
{
	pWhere->pVtbl = g_0000000141717548;
	pWhere->pFirst = pThis->pFirst;
	pWhere->pSecond = pThis->pSecond;
	pThis->pFirst = nullptr;
	pThis->pSecond = nullptr;
	pWhere->pVtbl = g_0000000141800208;
	return pWhere;
}
