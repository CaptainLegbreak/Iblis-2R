// iblis: tls:exe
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

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The process allocator getter (0x140B3AC60), inlined where the list is freed.
inline IAllocator_415AEB00* GetAllocator_140114C80()
{
	static IAllocator_415AEB00* s_pAllocator = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
	return s_pAllocator;
}

struct Node_140114C80
{
	void* payload;                              // 0x00
	Node_140114C80* next;                       // 0x08
};

// Frees a list, its payloads and its owner.
// 0x0000000140114C80
void sub_0000000140114C80(Node_140114C80** owner)
{
	if (!owner)
		return;
	Node_140114C80* node = *owner;
	if (node)
	{
		do
		{
			Node_140114C80* next = node->next;
			GetAllocator_140114C80()->Free(node->payload);
			GetAllocator_140114C80()->Free(node);
			node = next;
		}
		while (node);
	}
	sub_0000000140B3AC60()->Free(owner);
}
