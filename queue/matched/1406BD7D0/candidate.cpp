struct Allocator_141A87F18
{
	virtual void Slot0();
	virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Object_1406BD650;
Object_1406BD650* sub_00000001406BD650(Object_1406BD650* pThis, void* pArg1, void* pArg2);   // 0x00000001406BD650

// 0x00000001406BD7D0
void* sub_00000001406BD7D0(void* pUnused, void* pArg1, void* pArg2)
{
	void* pMemory = reinterpret_cast<Allocator_141A87F18*>((char*)&g_0000000141A87F18)->Alloc(0x148, 4);
	if (pMemory)
	{
		return ((void*)sub_00000001406BD650((Object_1406BD650*)pMemory, pArg1, pArg2));
	}
	return nullptr;
}
