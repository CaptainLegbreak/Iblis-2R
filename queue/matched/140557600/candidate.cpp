// The virtual move of a callable: base vtable, captured id copied, captured object moved by its own move, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164CD10[];   // 0x000000014164CD10

struct Capture_140557600
{
	void sub_000000014051CCB0(Capture_140557600* pSource);   // 0x000000014051CCB0
};

struct Callable_140557600
{
	void** pVtbl;              // +0x00
	int nId;                   // +0x08
	char pad0C[0x4];
	Capture_140557600 tCapture;       // +0x10
};

// 0x0000000140557600
Callable_140557600* sub_0000000140557600(Callable_140557600* pThis, Callable_140557600* pWhere)
{
	pWhere->pVtbl = g_000000014162B7F8;
	pWhere->nId = pThis->nId;
	pWhere->tCapture.sub_000000014051CCB0(&pThis->tCapture);
	pWhere->pVtbl = g_000000014164CD10;
	return pWhere;
}
