
#include <string.h>
#include <new>
// Actual scalar placement value-initialization reconstructs the observed per-element zero construction.

struct Array{unsigned short* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_000000014024BD10(Array*,unsigned long long); // 0x000000014024BD10
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Array* self,unsigned short* first,unsigned short* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(unsigned short));self->size=first+count-self->data;}}
inline void Resize(Array* array,unsigned long long size){if(size<array->size)Erase_14024BE10(array,array->data+size,array->data+array->size);else if(size>array->size){sub_000000014024BD10(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) unsigned short();++p;}array->size=size;}}
struct Context{void* unused;Array* array;};
// 0x14024FDC0
unsigned short* sub_000000014024FDC0(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}

