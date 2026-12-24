
#include <string.h>
#include <new>
// non-original: opaque data-element storage view, sized by the observed native stride; field identities remain unknown.
struct Record_000000014025C760{char bytes[1921];};
struct Grow_000000014025DA70{Record_000000014025C760* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_000000014025DA70(Grow_000000014025DA70*,unsigned long long); // 0x000000014025DA70
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_140206AC0(Grow_000000014025DA70* self,Record_000000014025C760* first,Record_000000014025C760* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Record_000000014025C760));self->size=first+count-self->data;}}
inline void Resize(Grow_000000014025DA70* array,unsigned long long size){if(size<array->size)Erase_140206AC0(array,array->data+size,array->data+array->size);else if(size>array->size){sub_000000014025DA70(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Record_000000014025C760();++p;}array->size=size;}}
struct Context{void* unused;Grow_000000014025DA70* array;};
// 0x14025EAD0
Record_000000014025C760* sub_000000014025EAD0(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
