
#include <string.h>
#include <new>
// non-original: opaque data-element storage view, sized by the observed native stride; field identities remain unknown.
struct Element_140266DD0{char bytes[232];};
struct Grow_0000000140267770{Element_140266DD0* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_0000000140267770(Grow_0000000140267770*,unsigned long long); // 0x0000000140267770
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Grow_0000000140267770* self,Element_140266DD0* first,Element_140266DD0* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Element_140266DD0));self->size=first+count-self->data;}}
inline void Resize(Grow_0000000140267770* array,unsigned long long size){if(size<array->size)Erase_14024BE10(array,array->data+size,array->data+array->size);else if(size>array->size){sub_0000000140267770(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Element_140266DD0();++p;}array->size=size;}}
struct Context{void* unused;Grow_0000000140267770* array;};
// 0x140269240
Element_140266DD0* sub_0000000140269240(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
