// The virtual move of a callable whose captures are plain values: base vtable, captures copied, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141646720[];   // 0x0000000141646720

struct Capture_1403BD6C0
{
	void* pValues[6];   // 0x30 bytes
};

struct Callable_1403BD6C0
{
	void** volatile pVtbl;       // +0x00
	void* pOwner;                // +0x08
	Capture_1403BD6C0 tCapture;  // +0x10
};

// 0x00000001403BD6C0
Callable_1403BD6C0* sub_00000001403BD6C0(Callable_1403BD6C0* pThis, Callable_1403BD6C0* pWhere)
{
	pWhere->pVtbl = g_000000014162B7F8;
	pWhere->pOwner = pThis->pOwner;
	pWhere->tCapture = pThis->tCapture;
	pWhere->pVtbl = g_0000000141646720;
	return pWhere;
}
