// iblis: eh:sc
inline void* operator new(unsigned long long nSize, void* pWhere) noexcept { return pWhere; }

struct IAllocator_415AEB00
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

struct DefaultAllocator_140B3AC60 : IAllocator_415AEB00
{
	void Slot0() override;   // 0x00000001405DB460
	void Slot1() override;   // 0x0000000140B3AB00
	void Slot2() override;   // 0x0000000140B3AB40
	void Slot3() override;   // 0x0000000140B3ABB0
	void Free(void* pMemory) override;   // 0x0000000140B3ABF0
	virtual void Slot5();   // 0x0000000140B3AC30
};

extern DefaultAllocator_140B3AC60 g_0000000141FA3C18;   // 0x0000000141FA3C18

// The process allocator getter (0x140B3AC60), inlined here.
inline IAllocator_415AEB00* GetAllocator_140AB1920()
{
	static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
	return s_pAllocator;
}

struct Holder_140AB1920
{
	void* pUnk00;                               // 0x00
	void* pData;                                // 0x08

	~Holder_140AB1920();
};

// Destructor: frees the held block through the process allocator.
// 0x0000000140AB1920
Holder_140AB1920::~Holder_140AB1920()
{
	if (pData)
		GetAllocator_140AB1920()->Free(pData);
}
