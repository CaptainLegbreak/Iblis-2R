using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original allocator-slot physical ABI model, canonical accessor retained.
static inline void*Allocate(U64 bytes){auto a=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());auto fn=a->table->allocate;return fn(a,bytes,16);}static inline void Free(void*data){auto a=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());a->table->free(a,data);}
#include <string.h>
struct Block_57E710{U64 values[8];};struct Queue_57E710{Block_57E710**map;U64 mapSize,offset,size;};
// observed segmented deque-like queue. Not identified as MSVC deque: its8-element64B blocks and rotate-to-zero map growth differ from installed MSVC2-element16B blocks/offset-preserving growth.
static inline void Grow_57E710(Queue_57E710*self){U64 capacity=self->mapSize;if(capacity){U64 required=capacity+1;while(capacity<required)capacity*=2;}else capacity=8;auto map=static_cast<Block_57E710**>(Allocate(capacity*8));auto old=self->mapSize;U64 rotate=(old-1)&(self->offset>>3);memcpy(map,reinterpret_cast<const void*>(reinterpret_cast<U64>(self->map)+rotate*8),(old-rotate)*8);memcpy(map+(self->mapSize-rotate),self->map,rotate*8);memset(map+self->mapSize,0,(capacity-self->mapSize)*8);auto previous=self->map;Free(previous);self->map=map;self->mapSize=capacity;}
// 0x000000014050FD00
U64*sub_000000014050FD00(Queue_57E710*self){U64 offset=self->offset;if(!(offset&7)&&self->mapSize<=((self->size+8)>>3)){Grow_57E710(self);offset=static_cast<unsigned>(self->offset)&7;}++self->size;U64 next=offset-1;U64 index=(self->mapSize-1)&(next>>3);self->offset=next;if(!self->map[index])self->map[index]=static_cast<Block_57E710*>(Allocate(64));return self->map[index]->values+(next&7);}
