
#include <string.h>
#include <new>
// non-original: opaque data-element storage view, sized by the observed native stride; field identities remain unknown.
struct Element_140275690{char bytes[270];};
struct Grow_00000001402772F0{Element_140275690* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_00000001402772F0(Grow_00000001402772F0*,unsigned long long); // 0x00000001402772F0
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_140206AC0(Grow_00000001402772F0* self,Element_140275690* first,Element_140275690* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Element_140275690));self->size=first+count-self->data;}}
inline void Resize(Grow_00000001402772F0* array,unsigned long long size){if(size<array->size)Erase_140206AC0(array,array->data+size,array->data+array->size);else if(size>array->size){sub_00000001402772F0(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Element_140275690();++p;}array->size=size;}}
struct Context{void* unused;Grow_00000001402772F0* array;};
// 0x140277A80
Element_140275690* sub_0000000140277A80(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
