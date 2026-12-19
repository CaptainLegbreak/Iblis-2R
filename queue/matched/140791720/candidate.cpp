#include <cstring>
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x140BB4BD0
using AllocHook_140791720=void*(*)(unsigned long long,unsigned long long,const char*,int,const char*);
extern AllocHook_140791720 g_0000000141EF8698; // 0x141EF8698
extern const char g_00000001415F6C40[]; // 0x1415F6C40
struct Table_140791720{void*data;int count,capacity;unsigned char rest[120];};
inline void* Allocate_140791720(IAllocator_415AEB00*a,unsigned long long size,unsigned long long align){struct V{void*unused;void*(*allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long);};auto fn=*(decltype(V::allocate) volatile*)&(*(V**)a)->allocate;return fn(a,size,align);}
// non-original: volatile allocator function/hook snapshots preserves eager global read; inferred table layout, allocation hook, zero-initialized member block.
// 0x140791720
void sub_0000000140791720(Table_140791720*t){auto hook=*(AllocHook_140791720 volatile*)&g_0000000141EF8698;t->capacity=128;t->count=0;void*p;if(hook)p=hook(2048,16,g_00000001415F6C40,0,g_00000001415F6C40);else{auto a=sub_0000000140BB4BD0();p=Allocate_140791720(a,2048,16);}t->data=p;memset(p,0,(unsigned long long)(long long)t->capacity*16);memset(t->rest,0,sizeof t->rest);}






