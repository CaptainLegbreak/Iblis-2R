#include <cstring>
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x140B3AC60
using AllocHook_1406FD840=void*(*)(unsigned long long,unsigned long long,const char*,int,const char*);
extern AllocHook_1406FD840 g_0000000141E09430; // 0x141E09430
struct Table_140727BB0{void*data;int count,capacity;unsigned char rest[120];};
inline void* Allocate_140727BB0(IAllocator_415AEB00*a,unsigned long long size,unsigned long long align){struct V{void*unused;void*(*allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long);};auto fn=*(decltype(V::allocate) volatile*)&(*(V**)a)->allocate;return fn(a,size,align);}
// non-original: volatile allocator function/hook snapshots preserves eager global read; inferred table layout, allocation hook, zero-initialized member block.
// 0x140727BB0
void sub_0000000140727BB0(Table_140727BB0*t){auto hook=*(AllocHook_1406FD840 volatile*)&g_0000000141E09430;t->capacity=128;t->count=0;void*p;if(hook)p=hook(2048,16,"",0,"");else{auto a=sub_0000000140B3AC60();p=Allocate_140727BB0(a,2048,16);}t->data=p;memset(p,0,(unsigned long long)(long long)t->capacity*16);memset(t->rest,0,sizeof t->rest);}

