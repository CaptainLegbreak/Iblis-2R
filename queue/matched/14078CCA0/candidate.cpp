#include <intrin.h>
void sub_0000000140776D20(void*,const void*,long long); // 0x0000000140776D20
struct Ref_14078CCA0{virtual void Slot0();virtual void Destroy();volatile long count;};
struct Array_14078CCA0{Ref_14078CCA0** data;int size,capacity; void Erase(unsigned first,unsigned last);};
// Inferred reference-array interval erase; negative-index destruction then move tail.
// 0x000000014078CCA0
void Array_14078CCA0::Erase(unsigned first,unsigned last){auto self=this;auto end=self->data+last;for(long long i=(int)(first-last);i<0;++i){auto object=end[i];if(object&&_InterlockedExchangeAdd(&object->count,-1)==1)object->Destroy();}int tail=self->size-last;if(tail)sub_0000000140776D20(self->data+first,self->data+last,(unsigned long long)(unsigned)tail*8);self->size=tail+first;}


