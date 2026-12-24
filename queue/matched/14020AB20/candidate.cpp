
#include <string.h>
#include <new>
struct Array_000000014009C390{unsigned* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_000000014009C760(Array_000000014009C390*,unsigned long long); // 0x000000014009C760
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_140206AC0(Array_000000014009C390* self,unsigned* first,unsigned* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(unsigned));self->size=first+count-self->data;}}
inline void Resize(Array_000000014009C390* array,unsigned long long size){if(size<array->size)Erase_140206AC0(array,array->data+size,array->data+array->size);else if(size>array->size){sub_000000014009C760(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) unsigned();++p;}array->size=size;}}
struct Context{void* unused;Array_000000014009C390* array;};
// 0x14020AB20
unsigned* sub_000000014020AB20(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
