inline void* operator new(unsigned long long nSize, void* pWhere) noexcept { return pWhere; }

struct IAllocator_415AEB00
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
	void Slot0() override;   // 0x000000014064AC10
	void Slot1() override;   // 0x0000000140BB4A70
	void Slot2() override;   // 0x0000000140BB4AB0
	void Slot3() override;   // 0x0000000140BB4B20
	void Free(void* pMemory) override;   // 0x0000000140BB4B60
	virtual void Slot5();   // 0x0000000140BB4BA0
};

extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230

// Returns the process allocator, constructing the default one on first use.
// The pointer is volatile so it is stored when the guard runs, as retail does (otherwise our compiler folds it to a constant).
__forceinline IAllocator_415AEB00* InlineAllocator_B2BC00()
{
	static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
	return s_pAllocator;
}

IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_B2BC00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void*Reallocate(void*,unsigned long long,unsigned long long);virtual void Slot3();virtual void Free(void*);};
struct Array_B2BC00{unsigned int size;unsigned int pad4;unsigned int*data;unsigned int capacity;unsigned int Size()const{return size;}unsigned int Capacity()const{return capacity;}};
// Non-original physical allocator callable view preserves observed slots and actual typed arguments; complete canonical guarded allocator body is inlined only at the two observed inline sites, fallback allocation remains the real opaque entry.
inline void Resize_B2BC00(Array_B2BC00*p,unsigned int capacity){if(capacity==p->Size())return;auto old=p->data;p->capacity=capacity;auto allocator=(Allocator_B2BC00*)InlineAllocator_B2BC00();auto bytes=(unsigned long long)capacity*4;p->data=(unsigned int*)allocator->Reallocate(old,bytes,16);if(!p->data){p->data=(unsigned int*)((Allocator_B2BC00*)sub_0000000140BB4BD0())->Allocate(bytes,16);if(old){if(capacity>=p->Size())capacity=p->Size();for(unsigned int i=0;i<capacity;++i)p->data[i]=old[i];((Allocator_B2BC00*)InlineAllocator_B2BC00())->Free(old);}}}
// Inferred unsigned32 array reserve-by-additional count. Growth multiplier1.6f was read as a semantic float from the direct own-brief RIP reference under original-image coverage. No overflow guards or size updates added.
// 0x0000000140B2BC00
void sub_0000000140B2BC00(Array_B2BC00*p,unsigned int additional){unsigned int required=p->Size()+additional;if(required>p->Capacity()){unsigned int capacity=(unsigned int)((float)(unsigned long long)p->Capacity()*1.6f);if(required>capacity)capacity=required;Resize_B2BC00(p,capacity);}}

