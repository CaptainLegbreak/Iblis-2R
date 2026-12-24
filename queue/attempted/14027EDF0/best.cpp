#include <new>
struct Allocator{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};
Allocator* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// iblis: differs typed view of the allocator virtual allocation slot.
// non-original: explicit copy-constructor boundary models the observed twelve-byte element copy.
struct Record{float x,y,z;};
struct Array{Record*data;unsigned long long count,tag;alignas(4) char storage[36];};
// non-original: four-argument range-copy boundary retains the observed source/end/destination iterator roles.
inline void CopyRange(Array*self,Record*first,Record*last,Record*dest){auto n=last-first;if(n){if(static_cast<unsigned long long>(n)>3){dest=static_cast<Record*>(sub_0000000140B3AC60()->Allocate(n*sizeof(Record),16));self->data=dest;self->tag=static_cast<unsigned long long>(n)&0x7fffffffffffffffull;}// non-original: integer iterator displacement models the observed source-relative destination addressing without subtracting unrelated C++ pointers.
if(first!=last){auto displacement=reinterpret_cast<unsigned long long>(dest)-reinterpret_cast<unsigned long long>(first);do{auto out=reinterpret_cast<Record*>(reinterpret_cast<unsigned long long>(first)+displacement);new(out)Record(*first);++first;}while(first!=last);}self->count=n;}}
// 0x000000014027EDF0
Array* sub_000000014027EDF0(Array*self,const Array*source){self->count=0;self->tag=0x8000000000000003ull;auto dest=reinterpret_cast<Record*>(self->storage);self->data=dest;auto first=source->data;auto last=first+source->count;CopyRange(self,first,last,dest);return self;}
