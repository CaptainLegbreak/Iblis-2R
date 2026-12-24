#include <intrin.h>
struct Allocator_BC7EF0{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};
struct Block_BC7EF0{Block_BC7EF0*next,*previous;void*free;unsigned int bytes,stride,count;bool inactive;char pad25[3];void*base;};
inline void Insert_BC7EF0(Block_BC7EF0*head,Block_BC7EF0*block){block->previous=head->previous;block->next=head;head->previous=block;block->previous->next=block;}
struct Pool_BC7EF0{Allocator_BC7EF0*allocator;unsigned int stride,granularity,alignment;char pad14[0x14];Block_BC7EF0 head;char pad58[0x30];unsigned int used,available,blocks,maxBlocks;};
// non-original: compiler memory boundary after block-count publication preserves the observed increment-before-demand-reload phase.
// Non-original inferred segmented pool grow.32-bit products/rounded block-count and post-allocation stride reload preserve native arithmetic and callback-visible field phases.
// 0x0000000140B4DB50
void sub_0000000140B4DB50(Pool_BC7EF0*p,unsigned int required){if(p->used+p->available>=required)return;if(p->granularity*p->maxBlocks<required){auto rounded=required-1+p->granularity;rounded-=rounded%p->granularity;p->maxBlocks=rounded/p->granularity;}do{unsigned int bytes=p->granularity*p->stride;unsigned int allocatedBytes=bytes+48u;auto a=p->allocator; using Allocate=void*(*)(Allocator_BC7EF0*,unsigned long long,unsigned long long); auto fn=reinterpret_cast<Allocate>((*reinterpret_cast<void***>(a))[1]); auto base=(unsigned char*)fn(a,allocatedBytes,p->alignment);unsigned int stride=p->stride;// non-original: qualified initialization view preserves observed linked-block publication order.
auto block=(volatile Block_BC7EF0*)(base+bytes);block->next=const_cast<Block_BC7EF0*>(block);block->previous=const_cast<Block_BC7EF0*>(block);block->base=base;block->free=nullptr;block->bytes=bytes;block->stride=stride;block->inactive=false;block->count=bytes/stride;p->available+=p->granularity;Insert_BC7EF0(&p->head,const_cast<Block_BC7EF0*>(block));++p->blocks;_ReadWriteBarrier();}while(p->used+p->available<required);}







