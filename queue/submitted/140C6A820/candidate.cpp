using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original: physical allocator-slot ABI view preserves canonical accessor declaration.
#include <new>
struct String_000000014005D060{char*pData;U64 nSize;U64 nCapacity:63;U64 bNotOwned:1;char aBuffer[16];
String_000000014005D060(String_000000014005D060&&); // 0x000000014005D060
~String_000000014005D060(){if(!bNotOwned){auto storage=pData;auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());a->table->free(a,storage);}}};
struct Named{int nId;String_000000014005D060 sText;};
struct Pair{U64 nKey;String_000000014005D060 first;Named second;};
struct Array{Pair*data;U64 size;U64 capacity:63;U64 notOwned:1;};
inline void DestroyRange(Pair*first,Pair*last){for(;first!=last;++first)first->~Pair();}
// 0x0000000140C6A820
void sub_0000000140C6A820(Array*self,U64 required){if(required>self->capacity){U64 capacity=self->capacity+(self->capacity>>1);if(capacity<required)capacity=required;self->capacity=capacity;auto allocator=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());auto allocate=allocator->table->allocate;auto data=static_cast<Pair*>(allocate(allocator,capacity*sizeof(Pair),16));auto first=self->data;auto last=first+self->size;auto dest=data;for(;first!=last;++dest,++first)new(dest)Pair(static_cast<Pair&&>(*first));DestroyRange(self->data,self->data+self->size);if(!self->notOwned){auto old=self->data;auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());a->table->free(a,old);}self->data=data;self->notOwned=0;}}
