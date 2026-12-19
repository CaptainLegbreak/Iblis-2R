
#include <string.h>
#include <new>
// non-original: opaque data-element storage view, sized by the observed native stride; field identities remain unknown.
struct Element_14029CA90{char bytes[360];};
struct Grow_000000014029CE70{Element_14029CA90* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_000000014029CE70(Grow_000000014029CE70*,unsigned long long); // 0x000000014029CE70
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Grow_000000014029CE70* self,Element_14029CA90* first,Element_14029CA90* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Element_14029CA90));self->size=first+count-self->data;}}
inline void Resize(Grow_000000014029CE70* array,unsigned long long size){if(size<array->size)Erase_14024BE10(array,array->data+size,array->data+array->size);else if(size>array->size){sub_000000014029CE70(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Element_14029CA90();++p;}array->size=size;}}
struct Context{void* unused;Grow_000000014029CE70* array;};
// 0x14029D090
Element_14029CA90* sub_000000014029D090(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
