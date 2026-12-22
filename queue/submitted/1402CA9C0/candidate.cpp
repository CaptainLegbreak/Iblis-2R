#include "D2Assert.h"
#include <cstring>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual submitted initializer returns its static object, unused here.
struct Heap;struct HeapVtbl {void* slot0;void* (*Allocate)(Heap*,unsigned,unsigned);};struct Heap {HeapVtbl* pVtbl;};
extern Heap g_0000000141D0B100; // 0x0000000141D0B100
// iblis: differs typed view of the existing global heap's allocation slot8.
struct Table {void* data;unsigned long long capacity;void* extra;unsigned long long count;unsigned value;unsigned reserved;};
// 0x00000001402CA9C0
Table* sub_00000001402CA9C0(){sub_00000001407D0100();auto self=(Table*)g_0000000141D0B100.pVtbl->Allocate(&g_0000000141D0B100,40,16);std::memset(self,0,40);sub_00000001407D0100();Heap* h=&g_0000000141D0B100;auto pfn=h->pVtbl->Allocate;auto data=pfn(h,96,1);std::memset(data,0,96);D2_ASSERT(self);self->data=data;self->extra=nullptr;self->count=0;self->value=0;self->capacity=768;return self;}
