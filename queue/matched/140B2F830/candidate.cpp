struct Adapter_140B2F0D0{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
Adapter_140B2F0D0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};struct DefaultAllocator{const void*pVtbl;};
extern IAllocator* g_pAllocator; // 0x0000000141F2E780
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141F2E6B8
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern const char g_00000001417774A8[]; // 0x00000001417774A8
inline IAllocator*GetAllocator(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_0000000141788AB8;g_pAllocator=reinterpret_cast<IAllocator*>(&g_DefaultAllocator);}return g_pAllocator;}

struct Allocation{char unknown[0x10];char*payload;};struct Owner{const void*vtable;char unknown[0x18];Allocation*memory;};
// Inferred deleting destructor; payload allocation carries observed eight-byte prefix, owner allocator is separate.
// 0x0000000140B2F830
Owner* sub_0000000140B2F830(Owner*self,unsigned flags){self->vtable=g_00000001417774A8;auto memory=self->memory;if(memory){auto payload=memory->payload;if(payload)sub_0000000140B2F0D0()->Free(payload-8);sub_0000000140B2F0D0()->Free(memory);}if(flags&1)GetAllocator()->Free(self);return self;}

