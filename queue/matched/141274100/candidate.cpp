typedef unsigned long long size_t;

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The default allocator, set up on first use.
inline IAllocator* GetAllocator()
{
	if (!g_0000000141F2E780)
	{
		g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
		g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
	}
	return g_0000000141F2E780;
}

extern char g_00000001417EBA98[];   // 0x00000001417EBA98

struct ObjectStrc_141274100
{
	const void* pVtbl;                     // +0x00
	void* pUnk08;                          // +0x08
	void* pUnk10;                          // +0x10
	void* pUnk18;                          // +0x18
	void* pUnk20;                          // +0x20
	volatile bool bUnk28;                           // +0x28
	unsigned char pad29[0x3];
	int nUnk2C;                            // +0x2C
	void* pUnk30;                          // +0x30

	ObjectStrc_141274100()
	{
		pVtbl = g_00000001417EBA98;
		pUnk08 = nullptr;
		pUnk10 = nullptr;
		pUnk18 = nullptr;
		pUnk20 = nullptr;
		bUnk28 = 0x1;
		nUnk2C = 0;
		pUnk30 = nullptr;
	}

	static void* operator new(size_t nSize) noexcept
	{
		return GetAllocator()->Allocate(nSize, 16);
	}
};

// Allocates and constructs the object; its constructor is inlined.
// 0x0000000141274100
ObjectStrc_141274100* sub_0000000141274100()
{
	return new ObjectStrc_141274100();
}
