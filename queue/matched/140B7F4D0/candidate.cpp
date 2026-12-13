struct Object_140B7F4D0
{
	char unk0x00[0x18];
	int n18;                               // 0x18
	unsigned int nFlags;                   // 0x1C
	void* p20;                             // 0x20
	void* p28;                             // 0x28
	void* p30;                             // 0x30
	void (*pfnRelease)(void* pContext);    // 0x38
	void* pContext;                        // 0x40
	void* p48;                             // 0x48
	char unk0x50[0x78 - 0x50];
	void* p78;                             // 0x78
	int n80;                               // 0x80
	char unk0x84[0xA0 - 0x84];
	void* pA0;                             // 0xA0
	void* pA8;                             // 0xA8
	void* pB0;                             // 0xB0
	char unk0xB8[0x1B8 - 0xB8];
	long long n1B8;                        // 0x1B8
};

// Releases the bound context, then resets the object to its initial state (the context points back at the object itself).
// 0x0000000140B7F4D0
void sub_0000000140B7F4D0(Object_140B7F4D0* pThis)
{
	if (pThis->pfnRelease)
		pThis->pfnRelease(pThis->pContext);
	pThis->pContext = pThis;
	pThis->p28 = nullptr;
	pThis->nFlags &= ~4u;
	pThis->p30 = nullptr;
	pThis->pfnRelease = nullptr;
	pThis->p20 = nullptr;
	pThis->p48 = nullptr;
	pThis->p78 = nullptr;
	pThis->pA0 = nullptr;
	pThis->pA8 = nullptr;
	pThis->pB0 = nullptr;
	pThis->n18 = 0;
	pThis->n80 = 0;
	pThis->n1B8 = 1;
}
