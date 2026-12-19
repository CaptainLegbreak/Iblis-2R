// The virtual move of a callable: base vtable, captured id copied, captured object moved by its own move, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417394C8[];   // 0x00000001417394C8

struct Capture_1405C6010
{
	void sub_0000000140591720(Capture_1405C6010* pSource);   // 0x0000000140591720
};

struct Callable_1405C6010
{
	void** pVtbl;              // +0x00
	int nId;                   // +0x08
	char pad0C[0x4];
	Capture_1405C6010 tCapture;       // +0x10
};

// 0x00000001405C6010
Callable_1405C6010* sub_00000001405C6010(Callable_1405C6010* pThis, Callable_1405C6010* pWhere)
{
	pWhere->pVtbl = g_0000000141717548;
	pWhere->nId = pThis->nId;
	pWhere->tCapture.sub_0000000140591720(&pThis->tCapture);
	pWhere->pVtbl = g_00000001417394C8;
	return pWhere;
}
