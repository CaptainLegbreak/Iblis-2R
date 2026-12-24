struct Hooks_140AC6E00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0
struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};struct DefaultAllocator{const void*pVtbl;};
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern const char g_000000014169B820[]; // 0x000000014169B820
extern const char g_000000014168A180[]; // 0x000000014168A180
inline IAllocator*GetAllocator(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_000000014169B820;g_pAllocator=reinterpret_cast<IAllocator*>(&g_DefaultAllocator);}return g_pAllocator;}

struct Allocation{char unknown[0x10];char*payload;};struct Owner{const void*vtable;char unknown[0x18];Allocation*memory;};
// Inferred deleting destructor; payload allocation carries observed eight-byte prefix, owner allocator is separate.
// 0x0000000140AB55D0
Owner* sub_0000000140AB55D0(Owner*self,unsigned flags){self->vtable=g_000000014168A180;auto memory=self->memory;if(memory){auto payload=memory->payload;if(payload)sub_0000000140AB60C0()->Free(payload-8);sub_0000000140AB60C0()->Free(memory);}if(flags&1)GetAllocator()->Free(self);return self;}

