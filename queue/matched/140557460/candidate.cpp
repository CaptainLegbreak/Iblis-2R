// The virtual move of a callable: base vtable, captured id copied, captured object moved by its own move, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164C8D0[];   // 0x000000014164C8D0

struct Capture_140557460
{
	void Copy_140522D90(Capture_140557460* pSource);   // 0x0000000140522D90
};

struct Callable_140557460
{
	void** pVtbl;              // +0x00
	int nId;                   // +0x08
	char pad0C[0x4];
	Capture_140557460 tCapture;       // +0x10
};

// 0x0000000140557460
Callable_140557460* sub_0000000140557460(Callable_140557460* pThis, Callable_140557460* pWhere)
{
	pWhere->pVtbl = g_000000014162B7F8;
	pWhere->nId = pThis->nId;
	pWhere->tCapture.Copy_140522D90(&pThis->tCapture);
	pWhere->pVtbl = g_000000014164C8D0;
	return pWhere;
}
