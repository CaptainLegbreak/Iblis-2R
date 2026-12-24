
#include <string.h>
#include <new>
// non-original: opaque data-element storage view, sized by the observed native stride; field identities remain unknown.
struct Element_140298EC0{char bytes[240];};
struct Grow_0000000140299190{Element_140298EC0* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_0000000140299190(Grow_0000000140299190*,unsigned long long); // 0x0000000140299190
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_140206AC0(Grow_0000000140299190* self,Element_140298EC0* first,Element_140298EC0* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Element_140298EC0));self->size=first+count-self->data;}}
inline void Resize(Grow_0000000140299190* array,unsigned long long size){if(size<array->size)Erase_140206AC0(array,array->data+size,array->data+array->size);else if(size>array->size){sub_0000000140299190(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Element_140298EC0();++p;}array->size=size;}}
struct Context{void* unused;Grow_0000000140299190* array;};
// 0x140299250
Element_140298EC0* sub_0000000140299250(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
