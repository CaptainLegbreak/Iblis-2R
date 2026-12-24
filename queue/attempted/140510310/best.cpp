#include <new>
struct RefCount_1404D9940;
struct SharedPtr_57ED20{void*object;RefCount_1404D9940*rep;SharedPtr_57ED20(SharedPtr_57ED20&&other):object(other.object),rep(other.rep){other.object=nullptr;other.rep=nullptr;}};
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
using Allocate_57ED20=void*(*)(IAllocator_415AEB00*,unsigned long long,unsigned long long);
struct Array_57ED20{SharedPtr_57ED20*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
inline SharedPtr_57ED20*MoveRange_57ED20(SharedPtr_57ED20*first,SharedPtr_57ED20*last,SharedPtr_57ED20*out){while(first!=last){new(out)SharedPtr_57ED20(static_cast<SharedPtr_57ED20&&>(*first));++out;++first;}return out;}
// Non-original empty-destination move/reuse array prefix; owned source steals, nonowned source moves elements. Integer range count retains observed signed16B stride interpretation.
// 0x0000000140510310
void sub_0000000140510310(Array_57ED20*p,Array_57ED20*source){p->size=0;if(!source->notOwned){p->data=source->data;p->notOwned=0;p->size=source->size;p->capacity=source->capacity;source->capacity=0;source->data=nullptr;source->size=0;return;}auto first=source->data;auto last=first+source->size;auto count=(unsigned long long)((long long)((unsigned long long)last-(unsigned long long)first)>>4);if(count>p->capacity||!p->notOwned){auto a=sub_0000000140B3AC60();auto alloc=reinterpret_cast<Allocate_57ED20>((*reinterpret_cast<void***>(a))[1]);p->data=(SharedPtr_57ED20*)alloc(a,count*16,16);p->capacity=count;p->notOwned=0;}MoveRange_57ED20(first,last,p->data);p->size=count;}

