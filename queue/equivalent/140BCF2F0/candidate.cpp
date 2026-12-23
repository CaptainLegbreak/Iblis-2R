// Default C++14 retained after inert C++17 probe.
#include <string.h>
struct Alloc_BCF2F0;struct AllocVtbl_BCF2F0{void*slot0;void*(*Allocate)(Alloc_BCF2F0*,unsigned long long,unsigned long long);void*slots[2];void(*Free)(Alloc_BCF2F0*,void*);};
struct Alloc_BCF2F0{AllocVtbl_BCF2F0*vtable;};
struct Storage_BCF2F0{char*data;unsigned int size,capacity;};
struct String_BCF2F0{union{unsigned long long allocatorAndInline;struct{unsigned long long isInline:1,allocatorBits:63;};};union{struct{char*data;unsigned int size,capacity;};struct{char storage[23];unsigned char unused;};};Storage_BCF2F0 Storage(){if(*(unsigned char*)&allocatorAndInline&1)return{storage,23u-unused,23};return{data,size,capacity};}};
// Non-original inferred tagged-allocator/23-byte inline string prefix and exact virtual allocation ABI model.
// 0x0000000140BCF2F0
void sub_0000000140BCF2F0(String_BCF2F0*p,unsigned int required){auto view=p->Storage();auto old=view.data;auto size=view.size;auto capacity=view.capacity;if(required>capacity){unsigned int growth=capacity/2+capacity;if(required>growth)growth=required;if(growth<8)growth=8;auto allocator=(Alloc_BCF2F0*)(p->allocatorAndInline&~1ull);auto allocate=allocator->vtable->Allocate;auto data=(char*)allocate(allocator,(unsigned int)(growth+1),16);memcpy(data,old,size);if(!(*(unsigned char*)&p->allocatorAndInline&1)){allocator=(Alloc_BCF2F0*)(p->allocatorAndInline&~1ull);allocator->vtable->Free(allocator,old);}p->isInline=0;p->capacity=growth;p->data=data;data[size]=0;p->size=size;}}
