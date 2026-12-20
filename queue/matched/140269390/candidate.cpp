#include <string.h>
#include <new>
struct Array_1400959F0{unsigned long long* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};typedef Array_1400959F0 Array;
void sub_00000001400959F0(Array_1400959F0*,unsigned long long); // 0x00000001400959F0
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Array* self,unsigned long long* first,unsigned long long* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(unsigned long long));self->size=first+count-self->data;}}
inline void Resize(Array* array,unsigned long long size){if(size<array->size)Erase_14024BE10(array,array->data+size,array->data+array->size);else if(size>array->size){sub_00000001400959F0(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) unsigned long long();++p;}array->size=size;}}
struct Context{void* unused;Array* array;};
// 0x140269390
unsigned long long* sub_0000000140269390(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
