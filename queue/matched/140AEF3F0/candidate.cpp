struct Object_0000000140AEF3F0;

struct Allocator_0000000140AEF3F0
{
	virtual void Slot0() = 0;
	virtual void Slot1() = 0;
	virtual void Slot2() = 0;
	virtual void Slot3() = 0;
	virtual void Free(Object_0000000140AEF3F0* pObject) = 0;
};

struct Object_0000000140AEF3F0
{
	virtual ~Object_0000000140AEF3F0();
	void* pUnknown;                                   // +0x08
	Allocator_0000000140AEF3F0* pAllocator;           // +0x10

	void Destroy();
};

// 0x0000000140AEF3F0
void Object_0000000140AEF3F0::Destroy()
{
	Allocator_0000000140AEF3F0* pOwner = pAllocator;
	this->~Object_0000000140AEF3F0();
	pOwner->Free(this);
}
