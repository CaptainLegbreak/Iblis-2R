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

// Returns the process allocator, constructing the default one on first use.
// The pointer is volatile so it is stored when the guard runs, as retail does (otherwise our compiler folds it to a constant).
// 0x0000000140B3AC60
inline IAllocator_415AEB00* sub_0000000140B3AC60()
{
	static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
	return s_pAllocator;
}

struct Node_140114C80 { void* payload; Node_140114C80* next; };
// 0x0000000140114C80
void sub_0000000140114C80(Node_140114C80** owner)
{
 if(!owner)return;
 auto node=*owner;
 while(node){auto next=node->next;sub_0000000140B3AC60()->Free(node->payload);sub_0000000140B3AC60()->Free(node);node=next;}
 sub_0000000140B3AC60()->Free(owner);
}
