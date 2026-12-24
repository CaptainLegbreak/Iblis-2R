using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original observed allocator-slot ABI view retaining canonical accessor declaration.
#include <new>
struct Array_A16C60{U64*data;U64 size,capacity:63,notOwned:1;};
// 0x00000001409A4050
void sub_00000001409A4050(Array_A16C60*self,U64 required){if(required>self->capacity){U64 capacity=self->capacity+(self->capacity>>1);if(capacity<required)capacity=required;self->capacity=capacity;auto allocator=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());auto data=static_cast<U64*>(allocator->table->allocate(allocator,capacity*8,16));auto dest=data;auto end=self->data+self->size;for(auto src=self->data;src!=end;++src,++dest)new(dest)U64(*src);if(!self->notOwned){auto old=self->data;auto freeAllocator=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());freeAllocator->table->free(freeAllocator,old);}self->data=data;self->notOwned=0;}}
