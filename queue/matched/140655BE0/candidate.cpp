struct Allocator_141998D18
{
	virtual void Slot0();
	virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void* sub_0000000140655F90(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140655F90

// 0x0000000140655BE0
void* sub_0000000140655BE0(void* pUnused, void* pArg1, void* pArg2)
{
	void* pMemory = reinterpret_cast<Allocator_141998D18*>((char*)&g_0000000141998D18)->Alloc(0x35C8, 4);
	if (pMemory)
	{
		return sub_0000000140655F90(pMemory, pArg1, pArg2);
	}
	return nullptr;
}
