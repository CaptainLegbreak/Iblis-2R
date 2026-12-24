struct IAllocator_415AEB00
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct List_14029F9B0
{
	IAllocator_415AEB00* pAllocator;   // +0x00
	void* pFirst;   // +0x08
	void* pLast;    // +0x10

	List_14029F9B0();
	void Reset(int nFlags);   // 0x00000001400CCB80
};

// 0x000000014029F9B0
List_14029F9B0::List_14029F9B0()
	: pAllocator(sub_0000000140B3AC60()), pFirst(nullptr), pLast(nullptr)
{
	Reset(0);
}
