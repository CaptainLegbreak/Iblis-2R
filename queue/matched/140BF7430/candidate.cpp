struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_000000014169B820[]; // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
extern const char g_0000000141645A60[]; // 0x0000000141645A60
struct Element_14047E150{char data[0x540];};
void sub_000000014047E150(Element_14047E150*,Element_14047E150*); // 0x000000014047E150
struct Object_140BF7430{const void* vtable;char unknown[0x28];Element_14047E150* data;unsigned long long size;long long capacity;};
inline IAllocator* GetAllocator_140BF7430(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_000000014169B820;g_pAllocator=(IAllocator*)&g_DefaultAllocator;}return g_pAllocator;}
// Inferred deleting destructor: destroy element range then optional allocator delete.
// 0x0000000140BF7430
Object_140BF7430* sub_0000000140BF7430(Object_140BF7430* self,unsigned flags){sub_000000014047E150(self->data,self->data+self->size);if(self->capacity>=0){auto memory=self->data;sub_0000000140B3AC60()->Free(memory);self->data=nullptr;}self->vtable=g_0000000141645A60;if(flags&1)GetAllocator_140BF7430()->Free(self);return self;}

