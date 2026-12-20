// Frees a singly linked list and its head through the process allocator. LTCG inlined the allocator getter
// (0x140BB4BD0, verified body below) for the nodes but kept the call for the head.
#include <new>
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The verified body of 0x140BB4BD0, which LTCG inlined into the node loop.
__forceinline IAllocator_415AEB00* GetAllocator_140132DA0()
{
	static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
	return s_pAllocator;
}

struct Node_140132DA0
{
	void* p00;                                  // 0x00
	Node_140132DA0* pNext;                      // 0x08
};

struct List_140132DA0
{
	Node_140132DA0* pHead;                      // 0x00
};

// 0x0000000140132DA0
void sub_0000000140132DA0(List_140132DA0* pList)
{
	if (!pList)
		return;
	for (Node_140132DA0* pNode = pList->pHead; pNode;)
	{
		Node_140132DA0* pNext = pNode->pNext;
		GetAllocator_140132DA0()->Free(pNode);
		pNode = pNext;
	}
	sub_0000000140BB4BD0()->Free(pList);
}
