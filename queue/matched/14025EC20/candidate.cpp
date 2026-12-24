
#include <string.h>
#include <new>
// non-original: opaque data-element storage view, sized by the observed native stride; field identities remain unknown.
struct Element_14025CF60{char bytes[0x18C];};
struct Grow_000000014025DCC0{Element_14025CF60* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_000000014025DCC0(Grow_000000014025DCC0*,unsigned long long); // 0x000000014025DCC0
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_140206AC0(Grow_000000014025DCC0* self,Element_14025CF60* first,Element_14025CF60* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Element_14025CF60));self->size=first+count-self->data;}}
inline void Resize(Grow_000000014025DCC0* array,unsigned long long size){if(size<array->size)Erase_140206AC0(array,array->data+size,array->data+array->size);else if(size>array->size){sub_000000014025DCC0(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Element_14025CF60();++p;}array->size=size;}}
struct Context{void* unused;Grow_000000014025DCC0* array;};
// 0x14025EC20
Element_14025CF60* sub_000000014025EC20(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
