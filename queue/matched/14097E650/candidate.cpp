#include "D2R/Allocator.h"
#include <intrin.h>
// non-original: memory-write completion boundary retains observed base-vtable publication before reading the first-buffer ownership flag.
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

extern const char g_000000014175F4F8[]; // 0x000000014175F4F8
struct Object_14097E650{const void* vtable;void* first;unsigned long long firstSize;long long firstCapacity;char gap[0x18];void* second;unsigned long long secondSize;long long secondCapacity;};

// Inferred deleting destructor of two owned buffers, publishing base vtable between member cleanups.
// 0x000000014097E650
Object_14097E650* sub_000000014097E650(Object_14097E650* self,unsigned flags){if(self->secondCapacity>=0){auto memory=self->second;sub_0000000140BB4BD0()->Free(memory);}self->vtable=g_000000014175F4F8;_ReadWriteBarrier();if(self->firstCapacity>=0){auto memory=self->first;sub_0000000140BB4BD0()->Free(memory);}if(flags&1)GetAllocator()->Free(self);return self;}
