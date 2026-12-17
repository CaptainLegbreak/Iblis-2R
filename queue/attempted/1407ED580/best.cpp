#include <intrin.h>
struct Ref{void*table;volatile long uses;};
struct Array_1407EA450{Ref**data;unsigned size,capacity;};
bool sub_00000001407EA450(Array_1407EA450*,unsigned); // 0x00000001407EA450
void sub_00000001407E6130(Ref**,int,unsigned); // 0x00000001407E6130
struct Slot{Ref*value;Slot(const Slot&other):value(other.value){if(value)_InterlockedIncrement(&value->uses);}};
#include <new>
// Non-original explicit pointee ownership copy model; observed nullable destination placement convention.
// 0x00000001407ED580
Array_1407EA450* sub_00000001407ED580(Array_1407EA450*self,const Array_1407EA450*other){if(self!=other){auto data=other->data;auto size=other->size;if(data!=self->data){sub_00000001407E6130(self->data,0,self->size);self->size=0;if(data&&size){if(size<=self->capacity||sub_00000001407EA450(self,size)){self->size=size;auto out=self->data;for(int i=0;static_cast<unsigned>(i)<size;++i,++out){if(out)new(out)Slot(*reinterpret_cast<const Slot*>(data+i));}}}}}return self;}


