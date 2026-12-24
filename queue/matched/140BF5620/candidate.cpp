struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_000000014169B820[]; // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
extern const char g_0000000141645A60[]; // 0x0000000141645A60
struct Object_140BF5620{const void* vtable;char unknown[0x28];void* first;unsigned long long firstSize;long long firstCapacity;char gap[0x10];void* second;unsigned long long secondSize;long long secondCapacity;};
inline IAllocator* GetAllocator_140BF5620(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_000000014169B820;g_pAllocator=(IAllocator*)&g_DefaultAllocator;}return g_pAllocator;}
// Inferred deleting destructor: two member buffers then final base-vtable publication.
// 0x0000000140BF5620
Object_140BF5620* sub_0000000140BF5620(Object_140BF5620* self,unsigned flags){if(self->secondCapacity>=0){auto data=self->second;sub_0000000140B3AC60()->Free(data);}if(self->firstCapacity>=0){auto data=self->first;sub_0000000140B3AC60()->Free(data);}self->vtable=g_0000000141645A60;if(flags&1)GetAllocator_140BF5620()->Free(self);return self;}
