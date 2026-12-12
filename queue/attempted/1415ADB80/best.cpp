struct IAllocator
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern unsigned long long g_00000001419D4578;   // 0x00000001419D4578
extern void* g_00000001419D4568;   // 0x00000001419D4568

// Destroys a global buffer: frees its memory unless the top bit of its capacity marks it as not owned.
// 0x00000001415ADB80
void sub_00000001415ADB80()
{
	if (g_00000001419D4578 & 0x8000000000000000ull)
		return;
	void* pMemory = g_00000001419D4568;
	sub_0000000140BB4BD0()->Free(pMemory);
}
