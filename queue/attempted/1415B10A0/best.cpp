struct IAllocator
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern long long g_00000001419EB7A0;   // 0x00000001419EB7A0
extern void* g_00000001419EB790;   // 0x00000001419EB790

// Destroys a global buffer: frees its memory unless the top bit of its capacity marks it as not owned.
// 0x00000001415B10A0
void sub_00000001415B10A0()
{
	if (g_00000001419EB7A0 < 0)
		return;
	void* pMemory = g_00000001419EB790;
	sub_0000000140BB4BD0()->Free(pMemory);
}
