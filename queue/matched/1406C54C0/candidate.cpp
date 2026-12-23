struct Allocator_141A87F18
{
	virtual void Slot0();
	virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void* sub_00000001406C5870(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001406C5870

// 0x00000001406C54C0
void* sub_00000001406C54C0(void* pUnused, void* pArg1, void* pArg2)
{
	void* pMemory = reinterpret_cast<Allocator_141A87F18*>((char*)&g_0000000141A87F18)->Alloc(0x35C8, 4);
	if (pMemory)
	{
		return sub_00000001406C5870(pMemory, pArg1, pArg2);
	}
	return nullptr;
}
