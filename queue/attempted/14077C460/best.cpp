#include <intrin.h>
struct Ref{void*table;volatile long uses;};
struct Array_140779330{Ref**data;unsigned size,capacity;};
bool sub_0000000140779330(Array_140779330*,unsigned); // 0x0000000140779330
void sub_0000000140775010(Ref**,int,unsigned); // 0x0000000140775010
struct Slot{Ref*value;Slot(const Slot&other):value(other.value){if(value)_InterlockedIncrement(&value->uses);}};
#include <new>
// Non-original explicit pointee ownership copy model; observed nullable destination placement convention.
// 0x000000014077C460
Array_140779330* sub_000000014077C460(Array_140779330*self,const Array_140779330*other){if(self!=other){auto data=other->data;auto size=other->size;if(data!=self->data){sub_0000000140775010(self->data,0,self->size);self->size=0;if(data&&size){if(size<=self->capacity||sub_0000000140779330(self,size)){self->size=size;auto out=self->data;for(int i=0;static_cast<unsigned>(i)<size;++i,++out){if(out)new(out)Slot(*reinterpret_cast<const Slot*>(data+i));}}}}}return self;}


