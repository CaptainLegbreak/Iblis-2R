using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original observed allocator-slot ABI view retaining canonical accessor declaration.
#include <new>
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0*,const char*,U64); // 0x000000014005CDB0
struct String_1400357E0{char*data;U64 size,capacity;char buffer[16];String_1400357E0(const String_1400357E0&source){sub_000000014005CDB0(this,source.data,source.size);}};
void sub_000000014005CDB0(String_1400357E0*,const char*,U64); // 0x000000014005CDB0
struct Pair_5EBA0{String_1400357E0 first,second;};
struct Range_5EBA0{const Pair_5EBA0*first,*last;};struct Array_5EBA0{Pair_5EBA0*data;U64 size,capacity;};
// 0x000000014005EA80
Array_5EBA0* sub_000000014005EA80(Array_5EBA0*self,const Range_5EBA0*source){auto last=source->last;auto first=source->first;self->data=nullptr;self->size=0;self->capacity=0;U64 count=last-first;auto allocator=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());auto allocate=allocator->table->allocate;auto dest=static_cast<Pair_5EBA0*>(allocate(allocator,count*sizeof(Pair_5EBA0),16));self->data=dest;self->capacity=count&0x7fffffffffffffffull;for(;first!=last;++first,++dest)new(dest)Pair_5EBA0(*first);self->size=count;return self;}
