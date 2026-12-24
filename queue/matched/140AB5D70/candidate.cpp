#include <intrin.h>


struct Allocator_B2FFD0{virtual void Slot0();virtual void*Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Entry_B2FFD0{unsigned int key;char rest[36];};
struct Table_B2FFD0{unsigned int*buckets;Entry_B2FFD0*entries;unsigned int*next;Allocator_B2FFD0*allocator;unsigned int capacity,count;};
// Non-original inferred chained hash-table layout and power-of-two bucket growth.
// 0x0000000140AB5D70
void sub_0000000140AB5D70(Table_B2FFD0*p,unsigned int required){unsigned int capacity=required;if(required&(required-1)){unsigned long bit;_BitScanReverse(&bit,required|1);capacity=1u<<(bit+1);}auto bytes=(unsigned long long)capacity*4;auto data=(unsigned int*)p->allocator->Alloc(bytes,16);for(unsigned int i=0;i<capacity;++i)data[i]=~0u;if(p->entries){for(unsigned int i=0;i<p->count;++i){unsigned long long bucket=(unsigned long long)p->entries[i].key&(unsigned long long)(capacity-1);p->next[i]=data[bucket];data[bucket]=i;}}p->allocator->Free(p->buckets);p->capacity=capacity;p->buckets=data;}
