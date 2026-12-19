
#include <string.h>
#include <new>
struct Array_00000001400AD110{unsigned* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_00000001400AD4E0(Array_00000001400AD110*,unsigned long long); // 0x00000001400AD4E0
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Array_00000001400AD110* self,unsigned* first,unsigned* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(unsigned));self->size=first+count-self->data;}}
inline void Resize(Array_00000001400AD110* array,unsigned long long size){if(size<array->size)Erase_14024BE10(array,array->data+size,array->data+array->size);else if(size>array->size){sub_00000001400AD4E0(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) unsigned();++p;}array->size=size;}}
struct Context{void* unused;Array_00000001400AD110* array;};
// 0x14024FEC0
unsigned* sub_000000014024FEC0(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
