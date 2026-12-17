using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original actual allocator-slot physical view; canonical accessor retained.
#include <new>
struct Array_BCAF0{unsigned short*data;U64 size,capacity:63,notOwned:1;void Move(Array_BCAF0&);};
inline void Array_BCAF0::Move(Array_BCAF0&other){auto self=this;auto source=&other;if(!source->notOwned){auto data=source->data;self->notOwned=0;self->data=data;self->size=source->size;self->capacity=source->capacity;source->data=nullptr;source->size=0;source->capacity=0;}else{self->size=0;auto first=source->data;auto last=first+source->size;U64 count=last-first;if(count>self->capacity||!self->notOwned){auto allocator=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());auto allocate=allocator->table->allocate;self->data=static_cast<unsigned short*>(allocate(allocator,count*2,16));self->capacity=count;self->notOwned=0;}auto dest=self->data;for(;first!=last;++first,++dest)new(dest)unsigned short(*first);self->size=count;}}

// 0x00000001400BCAF0
void sub_00000001400BCAF0(Array_BCAF0*self,Array_BCAF0*source){self->Move(*source);}
