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
// Actual verified BB4BD0 source inlined by LTCG here; unused out-of-line copy is not a separately submitted neighbor.
__forceinline IAllocator_415AEB00* sub_0000000140BB4BD0()
{
	static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
	return s_pAllocator;
}

// Non-original minimal relative intrusive-link layout; offset difference follows the actual signed32 backlink representation.
struct Link{Link* next;unsigned long long previous;};struct ListNode{void* value;Link link;};struct Owner{unsigned count;unsigned padding;ListNode* nodes;};
void sub_000000014023A3B0(ListNode*); // 0x000000014023A3B0
inline void Unlink(Link* link){if(auto next=link->next){auto prev=link->previous;Link** where;if(!(prev&1)&&prev){int delta=(int)(unsigned long long)link-(int)next->previous;where=(Link**)((char*)prev+delta);}else where=(Link**)(prev&~1ULL);*where=next;link->next->previous=link->previous;link->next=nullptr;link->previous=0;}}
// 0x000000014023A2A0
void sub_000000014023A2A0(Owner* owner){for(unsigned i=0;i<owner->count;++i){auto node=&owner->nodes[i];sub_000000014023A3B0(node);Unlink(&node->link);}if(owner->nodes)sub_0000000140BB4BD0()->Free(owner->nodes);}

