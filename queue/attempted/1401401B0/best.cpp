// iblis: std:c++17
#include <new>
#include <utility>
#include <memory>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// non-original: labelled physical allocation slot; legacy allocator declaration omits its actual return/size/alignment ABI.
struct AllocatorABI_1401401B0 {virtual void zero();virtual void* Allocate(unsigned long long,unsigned);};
inline void* Allocate_1401401B0(unsigned long long bytes){auto a=sub_0000000140BB4BD0();return reinterpret_cast<AllocatorABI_1401401B0*>(a)->Allocate(bytes,16);}
struct D2MovableRecordStrc {char data[0x108];D2MovableRecordStrc(D2MovableRecordStrc&&); // 0x0000000140096E20
};
struct Element_1400964F0;
void sub_00000001400964F0(Element_1400964F0*,Element_1400964F0*); // 0x00000001400964F0
// iblis: differs actual0x108-byte move records share the proven destructor range element extent.
struct Array_1401401B0 {D2MovableRecordStrc* data;unsigned long long size;unsigned long long capacity:63;unsigned long long borrowed:1;void Reserve(unsigned long long);};
inline void Array_1401401B0::Reserve(unsigned long long next){auto self=this;D2MovableRecordStrc* old;
if(next>self->capacity){auto half=self->capacity>>1;auto cap=self->capacity+((self->capacity+half>=next)?half:1);self->capacity=cap;
 auto fresh=(D2MovableRecordStrc*)Allocate_1401401B0(cap*sizeof(D2MovableRecordStrc));
 std::uninitialized_move(self->data,self->data+self->size,fresh);
 sub_00000001400964F0((Element_1400964F0*)self->data,(Element_1400964F0*)(self->data+self->size));
 if(!self->borrowed){auto p=self->data;sub_0000000140BB4BD0()->Free(p);}self->borrowed=0;self->data=fresh;old=fresh;}
}
// 0x00000001401401B0
void sub_00000001401401B0(Array_1401401B0* self,D2MovableRecordStrc* value){
 auto old=self->data;// non-original: flat-address signed displacement also supports a value external to the allocation without unrelated-pointer subtraction.
 auto index=(long long)((unsigned long long)value-(unsigned long long)old)/(long long)sizeof(D2MovableRecordStrc);
 if(self->size==self->capacity){self->Reserve(self->capacity+1);old=self->data;}
 if((unsigned long long)index<self->size)value=old+index;
 new(old+self->size)D2MovableRecordStrc(std::move(*value));++self->size;
}
