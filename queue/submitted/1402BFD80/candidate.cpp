
#include <string.h>
#include <new>
// non-original: opaque data-element storage view, sized by the observed native stride; field identities remain unknown.
struct Element_1402BDF10{char bytes[296];};
struct Grow_00000001402BF360{Element_1402BDF10* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_00000001402BF360(Grow_00000001402BF360*,unsigned long long); // 0x00000001402BF360
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Grow_00000001402BF360* self,Element_1402BDF10* first,Element_1402BDF10* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Element_1402BDF10));self->size=first+count-self->data;}}
inline void Resize(Grow_00000001402BF360* array,unsigned long long size){if(size<array->size)Erase_14024BE10(array,array->data+size,array->data+array->size);else if(size>array->size){sub_00000001402BF360(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Element_1402BDF10();++p;}array->size=size;}}
struct Context{void* unused;Grow_00000001402BF360* array;};
// 0x1402BFD80
Element_1402BDF10* sub_00000001402BFD80(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
