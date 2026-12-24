struct Allocator_141998D18
{
	virtual void Slot0();
	virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Object_14064DEA0;
Object_14064DEA0* sub_000000014064DEA0(Object_14064DEA0* pThis, void* pArg1, void* pArg2);   // 0x000000014064DEA0

// 0x000000014064E020
void* sub_000000014064E020(void* pUnused, void* pArg1, void* pArg2)
{
	void* pMemory = reinterpret_cast<Allocator_141998D18*>((char*)&g_0000000141998D18)->Alloc(0x148, 4);
	if (pMemory)
	{
		return ((void*)sub_000000014064DEA0((Object_14064DEA0*)pMemory, pArg1, pArg2));
	}
	return nullptr;
}
