using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original: observed allocator-slot ABI view retains canonical accessor declaration.
#include <new>
#include <string.h>
struct Array{U64*data;U64 size;U64 capacity:63;U64 notOwned:1;void Reserve(U64 required){if(required>capacity){U64 next=(capacity>>1)+capacity;if(next<required)next=required;capacity=next;auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());auto allocate=a->table->allocate;auto fresh=static_cast<U64*>(allocate(a,next*8,16));auto out=fresh;auto first=data;auto last=first+size;while(first!=last){new(out)U64(*first);++first;++out;}if(!notOwned){auto old=data;auto f=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());f->table->free(f,old);}data=fresh;notOwned=0;}}};
// 0x00000001402A3C20
void sub_00000001402A3C20(Array*self,U64 next){if(next<self->size){auto last=self->data+self->size;auto first=self->data+next;if(first!=last){auto count=self->data+self->size-last;memcpy(first,last,count*sizeof(U64));self->size=(first+count)-self->data;}}else if(next>self->size){self->Reserve(next);auto first=self->data+self->size;auto last=self->data+next;for(;first!=last;++first)new(first)U64();self->size=next;}}
