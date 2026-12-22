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

struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
	void Slot0() override;   // 0x000000014064AC10
	void Slot1() override;   // 0x0000000140BB4A70
	void Slot2() override;   // 0x0000000140BB4AB0
	void Slot3() override;   // 0x0000000140BB4B20
	void Free(void* pMemory) override;   // 0x0000000140BB4B60
	virtual void Slot5();   // 0x0000000140BB4BA0
};

extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230

// The process allocator getter (0x140BB4BD0), inlined here.
inline IAllocator_415AEB00* GetAllocator_140B2B9C0()
{
	static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
	return s_pAllocator;
}

struct Holder_140B2B9C0
{
	void* pUnk00;                               // 0x00
	void* pData;                                // 0x08

	~Holder_140B2B9C0();
};

// Destructor: frees the held block through the process allocator.
// 0x0000000140B2B9C0
Holder_140B2B9C0::~Holder_140B2B9C0()
{
	if (pData)
		GetAllocator_140B2B9C0()->Free(pData);
}
