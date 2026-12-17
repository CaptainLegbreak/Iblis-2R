// iblis: std:c++17
#include <string.h>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// non-original: labelled physical allocation slot; legacy allocator declaration omits its actual return/size/alignment ABI.
struct AllocatorABI_1401401B0 {virtual void zero();virtual void* Allocate(unsigned long long,unsigned);};
inline void* Allocate_1401401B0(unsigned long long bytes){auto a=sub_0000000140BB4BD0();return reinterpret_cast<AllocatorABI_1401401B0*>(a)->Allocate(bytes,16);}
struct Record_140266EE0 {char bytes[232];};
struct Array_140266EE0 {Record_140266EE0* data;unsigned long long size;union {struct {unsigned long long capacity:63;unsigned long long borrowed:1;};unsigned long long header;};void MoveFrom(Array_140266EE0&);void Assign(Record_140266EE0*,Record_140266EE0*);};
inline void Array_140266EE0::Assign(Record_140266EE0* first,Record_140266EE0* last){auto self=this;
 self->size=0;auto count=(unsigned long long)(last-first);
 if(count>self->capacity||!self->borrowed){self->data=(Record_140266EE0*)Allocate_1401401B0(count*sizeof(Record_140266EE0));self->header=count&0x7fffffffffffffffull;}
 auto dest=self->data;for(auto p=first;p!=last;++dest,++p)memcpy(dest,p,sizeof *dest);
 self->size=count;
}
// 0x0000000140266EE0
void Array_140266EE0::MoveFrom(Array_140266EE0& source){auto self=this;auto other=&source;
 if(!other->borrowed){auto p=other->data;self->borrowed=0;self->data=p;self->size=other->size;self->capacity=other->capacity;other->data=nullptr;other->size=0;other->capacity=0;return;}
 Assign(other->data,other->data+other->size);
}
