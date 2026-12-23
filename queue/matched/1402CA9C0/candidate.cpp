#include "D2Assert.h"
#include <cstring>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual submitted initializer returns its static object, unused here.
struct IAllocator_415AEB00;struct HeapVtbl {void* slot0;void* (*Allocate)(IAllocator_415AEB00*,unsigned,unsigned);};struct IAllocator_415AEB00 {HeapVtbl* pVtbl;};
extern IAllocator_415AEB00 allocator; // 0x0000000141D0B100
struct Table {void* data;unsigned long long capacity;void* extra;unsigned long long count;unsigned value;unsigned reserved;};
// 0x00000001402CA9C0
Table* sub_00000001402CA9C0(){sub_00000001407D0100();auto self=(Table*)allocator.pVtbl->Allocate(&allocator,40,16);std::memset(self,0,40);sub_00000001407D0100();IAllocator_415AEB00* h=&allocator;auto pfn=h->pVtbl->Allocate;auto data=pfn(h,96,1);std::memset(data,0,96);D2_ASSERT(self);self->data=data;self->extra=nullptr;self->count=0;self->value=0;self->capacity=768;return self;}
