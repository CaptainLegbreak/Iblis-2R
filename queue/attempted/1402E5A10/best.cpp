
#include <string.h>
#include <new>
// non-original: opaque data-element storage view, sized by the observed native stride; field identities remain unknown.
struct Element_1402E56A0{char bytes[224];};
struct Grow_00000001402E5950{Element_1402E56A0* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_00000001402E5950(Grow_00000001402E5950*,unsigned long long); // 0x00000001402E5950
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Grow_00000001402E5950* self,Element_1402E56A0* first,Element_1402E56A0* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Element_1402E56A0));self->size=first+count-self->data;}}
inline void Resize(Grow_00000001402E5950* array,unsigned long long size){if(size<array->size)Erase_14024BE10(array,array->data+size,array->data+array->size);else if(size>array->size){sub_00000001402E5950(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Element_1402E56A0();++p;}array->size=size;}}
struct Context{void* unused;Grow_00000001402E5950* array;};
// 0x1402E5A10
Element_1402E56A0* sub_00000001402E5A10(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
