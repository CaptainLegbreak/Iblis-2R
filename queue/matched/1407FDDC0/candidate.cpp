#include <intrin.h>
void sub_00000001407E7E40(void*,const void*,long long); // 0x00000001407E7E40
struct Ref_1407FDDC0{virtual void Slot0();virtual void Destroy();volatile long count;};
struct Array_1407FDDC0{Ref_1407FDDC0** data;int size,capacity; void Erase(unsigned first,unsigned last);};
// Inferred reference-array interval erase; negative-index destruction then move tail.
// 0x00000001407FDDC0
void Array_1407FDDC0::Erase(unsigned first,unsigned last){auto self=this;auto end=self->data+last;for(long long i=(int)(first-last);i<0;++i){auto object=end[i];if(object&&_InterlockedExchangeAdd(&object->count,-1)==1)object->Destroy();}int tail=self->size-last;if(tail)sub_00000001407E7E40(self->data+first,self->data+last,(unsigned long long)(unsigned)tail*8);self->size=tail+first;}


