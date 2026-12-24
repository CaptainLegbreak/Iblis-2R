// The virtual move of a callable: base vtable, captured id copied, captured object moved by its own move, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164CD10[];   // 0x000000014164CD10

struct Capture_1405575C0
{
	void Object_14053E190(Capture_1405575C0* pSource);   // 0x000000014053E190
};

struct Callable_1405575C0
{
	void** pVtbl;              // +0x00
	int nId;                   // +0x08
	char pad0C[0x4];
	Capture_1405575C0 tCapture;       // +0x10
};

// 0x00000001405575C0
Callable_1405575C0* sub_00000001405575C0(Callable_1405575C0* pThis, Callable_1405575C0* pWhere)
{
	pWhere->pVtbl = g_000000014162B7F8;
	pWhere->nId = pThis->nId;
	pWhere->tCapture.Object_14053E190(&pThis->tCapture);
	pWhere->pVtbl = g_000000014164CD10;
	return pWhere;
}
