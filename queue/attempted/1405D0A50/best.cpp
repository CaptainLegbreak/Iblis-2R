extern void* g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_0000000141739918[];   // 0x0000000141739918

struct Payload_00000001405D0A50
{
	void* p[4];
	int n20;
};

struct Callable_00000001405D0A50
{
	void** pVtbl;                       // +0x00
	Payload_00000001405D0A50 tPayload;  // +0x08
};

Payload_00000001405D0A50* sub_00000001405BEB00(Payload_00000001405D0A50* pTo, Payload_00000001405D0A50* pFrom);   // 0x00000001405BEB00

// 0x00000001405D0A50
Callable_00000001405D0A50* sub_00000001405D0A50(Callable_00000001405D0A50* pThis, Callable_00000001405D0A50* pWhere)
{
	pWhere->pVtbl = g_0000000141717B20;
	sub_00000001405BEB00(&pWhere->tPayload, &pThis->tPayload);
	pWhere->pVtbl = g_0000000141739918;
	return pWhere;
}
