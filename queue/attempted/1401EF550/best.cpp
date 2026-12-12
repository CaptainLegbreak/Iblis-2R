struct IAllocator_415AEB00
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1401EF550
{
	void* pData;          // +0x00
	long long nSize;      // +0x08
	long long nCapacity;  // +0x10, negative when the memory is not owned

	~Buffer_1401EF550();
};

// 0x00000001401EF550
Buffer_1401EF550::~Buffer_1401EF550()
{
	if (nCapacity < 0)
		return;
	void* pMemory = pData;
	sub_0000000140BB4BD0()->Free(pMemory);
}
