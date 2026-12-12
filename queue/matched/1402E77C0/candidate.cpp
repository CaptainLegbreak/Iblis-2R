struct IAllocator_415AEB00
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct List_1402E77C0
{
	IAllocator_415AEB00* pAllocator;   // +0x00
	void* pFirst;   // +0x08
	void* pLast;    // +0x10

	List_1402E77C0();
	void Reset(int nFlags);   // 0x00000001400E4190
};

// 0x00000001402E77C0
List_1402E77C0::List_1402E77C0()
	: pAllocator(sub_0000000140BB4BD0()), pFirst(nullptr), pLast(nullptr)
{
	Reset(0);
}
