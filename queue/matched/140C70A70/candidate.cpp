struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
extern const char g_00000001417320E0[]; // 0x00000001417320E0
struct Object_140C70A70{const void* vtable;char unknown[0x28];void* first;unsigned long long firstSize;long long firstCapacity;char gap[0x10];void* second;unsigned long long secondSize;long long secondCapacity;};
inline IAllocator* GetAllocator_140C70A70(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=(IAllocator*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
// Inferred deleting destructor: two member buffers then final base-vtable publication.
// 0x0000000140C70A70
Object_140C70A70* sub_0000000140C70A70(Object_140C70A70* self,unsigned flags){if(self->secondCapacity>=0){auto data=self->second;sub_0000000140BB4BD0()->Free(data);}if(self->firstCapacity>=0){auto data=self->first;sub_0000000140BB4BD0()->Free(data);}self->vtable=g_00000001417320E0;if(flags&1)GetAllocator_140C70A70()->Free(self);return self;}
