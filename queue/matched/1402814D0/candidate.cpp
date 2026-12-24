#include "D2Assert.h"
#include <cstring>
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs actual submitted initializer returns its static object, unused here.
struct IAllocator_415AEB00;struct HeapVtbl {void* slot0;void* (*Allocate)(IAllocator_415AEB00*,unsigned,unsigned);};struct IAllocator_415AEB00 {HeapVtbl* pVtbl;};
extern IAllocator_415AEB00 allocator; // 0x0000000141C1BEE0
struct Table {void* data;unsigned long long capacity;void* extra;unsigned long long count;unsigned value;unsigned reserved;};
// 0x00000001402814D0
Table* sub_00000001402814D0(){sub_000000014075F1C0();auto self=(Table*)allocator.pVtbl->Allocate(&allocator,40,16);std::memset(self,0,40);sub_000000014075F1C0();IAllocator_415AEB00* h=&allocator;auto pfn=h->pVtbl->Allocate;auto data=pfn(h,96,1);std::memset(data,0,96);D2_ASSERT(self);self->data=data;self->extra=nullptr;self->count=0;self->value=0;self->capacity=768;return self;}
