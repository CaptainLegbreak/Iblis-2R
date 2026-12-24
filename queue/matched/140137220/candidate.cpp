#include <intrin.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Node_1634B0{Node_1634B0*next;};
// Non-original shared8-byte zero scratch/volatile scalar read view models the observed two float-pair zeroing phases; final two volatile stores preserve their observed order. The union bit-view uses the pinned MSVC extension.
union Temp_1634B0{unsigned long long bits;float values[2];};
struct Pair_1634B0{float x,y;};
struct Table_1634B0{unsigned long long count;Node_1634B0**buckets;unsigned long long size,unknown;Pair_1634B0 min,max;unsigned long long extra;};
// Non-original inferred bucket-chain and scalar pair prefixes.
// 0x0000000140137220
void sub_0000000140137220(Table_1634B0*p){if(p->buckets){for(unsigned long long i=0;i<p->count;++i){auto node=p->buckets[i];while(node){auto next=node->next;sub_0000000140B3AC60()->Free(node);node=next;}p->buckets[i]=nullptr;}}p->size=0;_ReadWriteBarrier();volatile Temp_1634B0 temporary;temporary.bits=0;float x=temporary.values[0],y=temporary.values[1];temporary.bits=0;p->min.x=x;p->min.y=y;float a=temporary.values[0],b=temporary.values[1];*(volatile float*)&p->max.x=a;*(volatile float*)&p->max.y=b;p->extra=0;}
