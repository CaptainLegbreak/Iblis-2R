
#include <new>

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
__forceinline IAllocator_415AEB00* sub_0000000140B3AC60()
{
	static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
	return s_pAllocator;
}
struct TSLink{TSLink*m_prevlink;void*m_next;};struct ListNode{void*field00;TSLink m_link;};
void sub_00000001401F5180(ListNode*); // 0x00000001401F5180
struct Object{unsigned count;char pad4[4];ListNode*data;};
// 0x00000001401F5B00
void sub_00000001401F5B00(Object*object){for(unsigned i=0;i<object->count;++i)sub_00000001401F5180(&object->data[i]);if(object->data)sub_0000000140B3AC60()->Free(object->data);}
