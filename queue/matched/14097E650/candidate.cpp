#include <intrin.h>
// non-original: memory-write completion boundary retains observed base-vtable publication before reading the first-buffer ownership flag.
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
extern const char g_000000014175F4F8[]; // 0x000000014175F4F8
struct Object_14097E650{const void* vtable;void* first;unsigned long long firstSize;long long firstCapacity;char gap[0x18];void* second;unsigned long long secondSize;long long secondCapacity;};
inline IAllocator* GetAllocator_14097E650(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=(IAllocator*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
// Inferred deleting destructor of two owned buffers, publishing base vtable between member cleanups.
// 0x000000014097E650
Object_14097E650* sub_000000014097E650(Object_14097E650* self,unsigned flags){if(self->secondCapacity>=0){auto memory=self->second;sub_0000000140BB4BD0()->Free(memory);}self->vtable=g_000000014175F4F8;_ReadWriteBarrier();if(self->firstCapacity>=0){auto memory=self->first;sub_0000000140BB4BD0()->Free(memory);}if(flags&1)GetAllocator_14097E650()->Free(self);return self;}
