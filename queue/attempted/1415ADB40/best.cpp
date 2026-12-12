struct IAllocator
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern unsigned long long g_00000001419D45A8;   // 0x00000001419D45A8
extern void* g_00000001419D4598;   // 0x00000001419D4598

// Destroys a global buffer: frees its memory unless the top bit of its capacity marks it as not owned.
// 0x00000001415ADB40
void sub_00000001415ADB40()
{
	if ((long long)g_00000001419D45A8 < 0)
		return;
	void* pMemory = g_00000001419D4598;
	sub_0000000140BB4BD0()->Free(pMemory);
}
