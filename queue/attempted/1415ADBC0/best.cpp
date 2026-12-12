struct IAllocator
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern unsigned long long g_00000001419D4668;   // 0x00000001419D4668
extern void* g_00000001419D4658;   // 0x00000001419D4658

// Destroys a global buffer: frees its memory unless the top bit of its capacity marks it as not owned.
// 0x00000001415ADBC0
void sub_00000001415ADBC0()
{
	if (g_00000001419D4668 & 0x8000000000000000ull)
		return;
	void* pMemory = g_00000001419D4658;
	sub_0000000140BB4BD0()->Free(pMemory);
}
