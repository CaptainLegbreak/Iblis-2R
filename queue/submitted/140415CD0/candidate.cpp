// The virtual move of a callable whose captures are plain values: base vtable, captures copied, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141733A60[];   // 0x0000000141733A60

struct Capture_140415CD0
{
	void* pValues[6];   // 0x30 bytes
};

struct Callable_140415CD0
{
	void** volatile pVtbl;       // +0x00
	void* pOwner;                // +0x08
	Capture_140415CD0 tCapture;  // +0x10
};

// 0x0000000140415CD0
Callable_140415CD0* sub_0000000140415CD0(Callable_140415CD0* pThis, Callable_140415CD0* pWhere)
{
	pWhere->pVtbl = g_0000000141717548;
	pWhere->pOwner = pThis->pOwner;
	pWhere->tCapture = pThis->tCapture;
	pWhere->pVtbl = g_0000000141733A60;
	return pWhere;
}
