struct Allocator_141A87F18
{
	virtual void Slot0();
	virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

extern char g_0000000141A87F18[];   // 0x0000000141A87F18
void* sub_00000001406BD650(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001406BD650

// 0x00000001406BD7D0
void* sub_00000001406BD7D0(void* pUnused, void* pArg1, void* pArg2)
{
	void* pMemory = reinterpret_cast<Allocator_141A87F18*>(g_0000000141A87F18)->Alloc(0x148, 4);
	if (pMemory)
	{
		return sub_00000001406BD650(pMemory, pArg1, pArg2);
	}
	return nullptr;
}
