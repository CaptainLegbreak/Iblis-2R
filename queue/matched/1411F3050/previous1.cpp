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

extern void* g_00000001417DA768[];   // 0x00000001417DA768

struct ObjectStrc_1411F3050
{
	const void* pVtbl;                     // +0x00
	void* pUnk08;                          // +0x08
	void* pUnk10;                          // +0x10
	void* pUnk18;                          // +0x18
	void* pUnk20;                          // +0x20
	void* pUnk28;                          // +0x28
	volatile int nUnk30;                            // +0x30
	unsigned char pad34[0x4];

	ObjectStrc_1411F3050()
	{
		pVtbl = g_00000001417DA768;
		pUnk08 = nullptr;
		pUnk10 = nullptr;
		pUnk18 = nullptr;
		pUnk20 = nullptr;
		pUnk28 = nullptr;
		nUnk30 = 0x1;
	}

	static void* operator new(size_t nSize) noexcept
	{
		return GetAllocator()->Allocate(nSize, 16);
	}
};

// Allocates and constructs the object; its constructor is inlined.
// 0x00000001411F3050
ObjectStrc_1411F3050* sub_00000001411F3050()
{
	return new ObjectStrc_1411F3050();
}
