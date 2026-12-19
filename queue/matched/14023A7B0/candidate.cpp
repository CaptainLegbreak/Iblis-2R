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

// Returns the process allocator, constructing the default one on first use.
// The pointer is volatile so it is stored when the guard runs, as retail does (otherwise our compiler folds it to a constant).
__forceinline IAllocator_415AEB00* sub_0000000140BB4BD0()
{
	static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
	return s_pAllocator;
}
struct TSLink{TSLink*m_prevlink;void*m_next;};struct ListNode{void*field00;TSLink m_link;};
void sub_0000000140239E30(ListNode*); // 0x0000000140239E30
struct Object{unsigned count;char pad4[4];ListNode*data;};
// 0x000000014023A7B0
void sub_000000014023A7B0(Object*object){for(unsigned i=0;i<object->count;++i)sub_0000000140239E30(&object->data[i]);if(object->data)sub_0000000140BB4BD0()->Free(object->data);}
