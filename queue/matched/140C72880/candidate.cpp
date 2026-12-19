struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
extern const char g_00000001417320E0[]; // 0x00000001417320E0
struct Element_1404CA580{char data[0x540];};
void sub_00000001404CA580(Element_1404CA580*,Element_1404CA580*); // 0x00000001404CA580
struct Object_140C72880{const void* vtable;char unknown[0x28];Element_1404CA580* data;unsigned long long size;long long capacity;};
inline IAllocator* GetAllocator_140C72880(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=(IAllocator*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
// Inferred deleting destructor: destroy element range then optional allocator delete.
// 0x0000000140C72880
Object_140C72880* sub_0000000140C72880(Object_140C72880* self,unsigned flags){sub_00000001404CA580(self->data,self->data+self->size);if(self->capacity>=0){auto memory=self->data;sub_0000000140BB4BD0()->Free(memory);self->data=nullptr;}self->vtable=g_00000001417320E0;if(flags&1)GetAllocator_140C72880()->Free(self);return self;}

