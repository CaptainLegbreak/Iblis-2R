// iblis: std:c++17
#include <new>
using Size=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_88ABB0;
struct AllocatorTable_88ABB0{void(*slot0)();void*(*allocate)(Allocator_88ABB0*,Size,Size);void(*slot2)();void(*slot3)();void(*free)(Allocator_88ABB0*,void*);};
struct Allocator_88ABB0{AllocatorTable_88ABB0*table;};
// non-original observed trivial208-byte record value view; every byte is copied by the retail thirteen-vector transfer, with no inferred tail/padding.
struct Record_88ABB0{unsigned char value[208];};
struct Array_88ABB0{Record_88ABB0*data;Size size;Size capacity:63;Size notOwned:1;};
// 0x000000014088ABB0
void sub_000000014088ABB0(Array_88ABB0*self,Size requested){if(requested<=self->capacity)return;Size grown=self->capacity+(self->capacity>>1);if(grown<requested)grown=requested;self->capacity=grown;
 auto alloc=reinterpret_cast<Allocator_88ABB0*>(sub_0000000140BB4BD0());auto allocate=alloc->table->allocate;auto data=static_cast<Record_88ABB0*>(allocate(alloc,grown*sizeof(Record_88ABB0),16));
 auto first=self->data;auto last=first+self->size;auto out=data;while(first!=last){new(out)Record_88ABB0(*first);++first;++out;}
 if(!self->notOwned){auto old=self->data;auto a=reinterpret_cast<Allocator_88ABB0*>(sub_0000000140BB4BD0());a->table->free(a,old);}self->data=data;self->notOwned=0;
}
