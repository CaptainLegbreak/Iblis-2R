struct IAllocator
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void* Free(void* pMemory);
};

IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern long long g_00000001419EB6F8;   // 0x00000001419EB6F8
extern void* g_00000001419EB6E8;   // 0x00000001419EB6E8

// 0x00000001415B10E0
void* sub_00000001415B10E0()
{
	if (g_00000001419EB6F8 < 0)
		return nullptr;
	void* pMemory = g_00000001419EB6E8;
	return sub_0000000140BB4BD0()->Free(pMemory);
}
