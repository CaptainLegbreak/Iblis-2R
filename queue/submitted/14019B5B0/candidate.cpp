#include <new>
using U64=unsigned long long;
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x140BB4BD0
struct Allocator;struct Table{void*slot0;void*(*Allocate)(Allocator*,U64,U64);};struct Allocator{Table*table;};
// non-original actual Allocate-slot ABI view retains canonical accessor and Free declarations.
struct Record{char bytes[25];};struct Array{Record*data;U64 size;U64 capacity:63;U64 notOwned:1;};
inline void Construct(const Record*first,const Record*last,Record*out){for(;first!=last;++first,++out)new(out)Record(*first);}
// 0x14019B5B0
void sub_000000014019B5B0(Array*self,U64 required){if(required>self->capacity){U64 next=(self->capacity>>1)+self->capacity;if(next<required)next=required;self->capacity=next;auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());auto allocate=a->table->Allocate;auto fresh=static_cast<Record*>(allocate(a,next*sizeof(Record),16));Construct(self->data,self->data+self->size,fresh);if(!self->notOwned){auto old=self->data;sub_0000000140BB4BD0()->Free(old);}self->data=fresh;self->notOwned=0;}}
