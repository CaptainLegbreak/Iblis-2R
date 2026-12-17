
#include <string.h>
#include <new>
// non-original: opaque data-element storage view, sized by the observed native stride; field identities remain unknown.
struct Element_14024CDF0{char bytes[300];};
struct Grow_000000014024FB90{Element_14024CDF0* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_000000014024FB90(Grow_000000014024FB90*,unsigned long long); // 0x000000014024FB90
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Grow_000000014024FB90* self,Element_14024CDF0* first,Element_14024CDF0* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Element_14024CDF0));self->size=first+count-self->data;}}
inline void Resize(Grow_000000014024FB90* array,unsigned long long size){if(size<array->size)Erase_14024BE10(array,array->data+size,array->data+array->size);else if(size>array->size){sub_000000014024FB90(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Element_14024CDF0();++p;}array->size=size;}}
struct Context{void* unused;Grow_000000014024FB90* array;};
// 0x140250410
Element_14024CDF0* sub_0000000140250410(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
