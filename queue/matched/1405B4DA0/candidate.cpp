struct IAllocator
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

struct DefaultAllocator
{
	const void* pVtbl;
};

extern const char g_0000000141788AB8[];       // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;        // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
	if (!g_0000000141F2E780)
	{
		g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
		g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
	}
	return g_0000000141F2E780;
}

// operator delete: frees through the current allocator.
// 0x00000001405B4DA0
void sub_00000001405B4DA0(void* pMemory)
{
	IAllocator* pAllocator = GetAllocator();
	if (pMemory)
		pAllocator->Free(pMemory);
}
