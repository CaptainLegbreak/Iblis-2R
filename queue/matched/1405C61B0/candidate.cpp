// The virtual move of a callable: base vtable, captured id copied, captured object moved by its own move, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417398B8[];   // 0x00000001417398B8

struct Capture_1405C61B0
{
	void sub_000000014058B680(Capture_1405C61B0* pSource);   // 0x000000014058B680
};

struct Callable_1405C61B0
{
	void** pVtbl;              // +0x00
	int nId;                   // +0x08
	char pad0C[0x4];
	Capture_1405C61B0 tCapture;       // +0x10
};

// 0x00000001405C61B0
Callable_1405C61B0* sub_00000001405C61B0(Callable_1405C61B0* pThis, Callable_1405C61B0* pWhere)
{
	pWhere->pVtbl = g_0000000141717548;
	pWhere->nId = pThis->nId;
	pWhere->tCapture.sub_000000014058B680(&pThis->tCapture);
	pWhere->pVtbl = g_00000001417398B8;
	return pWhere;
}
