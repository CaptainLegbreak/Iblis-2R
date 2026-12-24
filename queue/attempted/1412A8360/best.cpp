using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original actual allocator-slot physical view; canonical accessor retained.
#include <string.h>
struct Array_A2CEF0{unsigned short*data;U64 size,capacity:63,notOwned:1;};
void sub_00000001409BA2E0(Array_A2CEF0*,U64); // 0x00000001409BA2E0
struct StringView_132E910{unsigned short*data;U64 size,capacity:63,notOwned:1;unsigned short firstInline;};
// non-original minimal observed string header/first inline character; no full original extent asserted.
static inline void Assign_132E910(StringView_132E910*self,unsigned short*first,U64 count){U64 index=(reinterpret_cast<long long>(first)-reinterpret_cast<long long>(self->data))>>1;sub_00000001409BA2E0(reinterpret_cast<Array_A2CEF0*>(self),count);auto data=self->data;if(count){if(index<self->size)memcpy(data,data+index,count*2);else memcpy(data,first,count*2);}self->data[count]=0;self->size=count;}
// 0x00000001412A8360
StringView_132E910* sub_00000001412A8360(StringView_132E910*self,StringView_132E910*source){if(!source->notOwned){if(!self->notOwned){auto old=self->data;auto allocator=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());allocator->table->free(allocator,old);}self->data=source->data;self->notOwned=0;self->size=source->size;self->capacity=source->capacity;source->size=0;source->data=&source->firstInline;source->capacity=15;source->notOwned=1;*source->data=0;}else{Assign_132E910(self,source->data,source->size);}return self;}
